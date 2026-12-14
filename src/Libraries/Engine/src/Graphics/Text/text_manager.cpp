#include "Kmpleete/Graphics/Text/text_manager.h"
#include "Kmpleete/Base/named_bool.h"
#include "Kmpleete/Core/assertion.h"
#include "Kmpleete/Localization/localization_base.h"
#include "Kmpleete/Localization/localization_translator.h"
#include "Kmpleete/Utils/string_utils.h"
#include "Kmpleete/Utils/vector_utils.h"
#include "Kmpleete/Event/event_queue.h"
#include "Kmpleete/Event/graphics_events.h"
#include "Kmpleete/Log/log.h"
#include "Kmpleete/Profile/profiler.h"

#include <cstring>


namespace Kmpleete
{
    namespace Graphics
    {
        TextManager::TextManager(const Assets::FontAssetManager& fontAssetManager, const Localization::LocalizationManager& localizationManager, const HashMap<StringID, Math::Rect2F>& viewports) noexcept
            : _fontAssetManager(fontAssetManager)
            , _localizationManager(localizationManager)
            , _viewports(viewports)
            , _state({ _localizationManager.GetLocaleSID(), 1.0f, "always_upToDate"_true })
        {}
        //--------------------------------------------------------------------------

        void TextManager::ProcessLocaleChange(const Localization::LocaleStrSID& localeSid)
        {
            if (_state.locale != localeSid)
            {
                _state.locale = localeSid;
                _renderData._validity = TextRenderData::Validity::Invalid;
            }
        }
        //--------------------------------------------------------------------------

        void TextManager::SetScale(float scale)
        {
            if (_state.scale != scale)
            {
                _state.scale = scale;
                _renderData._validity = TextRenderData::Validity::Invalid;
            }
        }
        //--------------------------------------------------------------------------

        void TextManager::Update(bool forced /*= false*/) KMP_PROFILING(ProfileLevelImportant)
        {
            if (_renderData._validity == TextRenderData::Validity::Valid && not forced)
            {
                return;
            }

            if (_renderData._validity == TextRenderData::Validity::Invalid || forced)
            {
                _ResetRenderData();
                Map<TextBufferClusterParameters, Vector<Pair<StringID, GlyphVerticesBufferPtr>>> sortedVertices;
                _PrepareClusters(sortedVertices, forced);
                _FillRenderData(sortedVertices);
            }
            else
            {
                _UpdateIndividualBuffers();
            }

            Events::QueueEvent(CreateUPtr<Events::TextRenderDataChangeEvent>());
        }}
        //--------------------------------------------------------------------------

        const TextRenderData& TextManager::GetTextRenderData() const noexcept
        {
            return _renderData;
        }
        //--------------------------------------------------------------------------

        BufferLayout TextManager::GetTextBufferLayout(UInt32 baseLocation /*= 0*/) const noexcept
        {
            return BufferLayout{ BufferElement(ShaderDataType::Float2, baseLocation),
                                 BufferElement(ShaderDataType::Float2, baseLocation + 1),
                                 BufferElement(ShaderDataType::Float4Packed8UNorm, baseLocation + 2)
            };
        }
        //--------------------------------------------------------------------------

        SizeT TextManager::AddBuffer(const StringID& bufferSid, const TextBufferParameters& parameters, Optional<bool> setRender /*= true*/, bool replace /*= false*/) KMP_PROFILING(ProfileLevelImportant)
        {
            TextBufferParameters storeParameters = parameters;
            const auto* fontAsset = &_fontAssetManager.GetAsset(storeParameters.clusterParameters.fontSid);
            KMP_ASSERT(fontAsset);
            const auto fontAssetSid = fontAsset->GetStringID();
            if (fontAssetSid != storeParameters.clusterParameters.fontSid)
            {
                KMP_LOG_WARN("font with sid '{}' not found, default will be used", parameters.clusterParameters.fontSid);
                storeParameters.clusterParameters.fontSid = fontAssetSid;
            }
            const auto* font = &fontAsset->GetFont();
            KMP_ASSERT(font);

            const auto viewportIter = _viewports.find(storeParameters.viewportSid);
            if (viewportIter == _viewports.cend())
            {
                KMP_LOG_ERROR("viewport '{}' is not found", storeParameters.viewportSid);
                return 0ULL;
            }

            if (_buffers.contains(bufferSid) && not replace)
            {
                KMP_LOG_WARN("text buffer '{}' already added", bufferSid);
                return 0ULL;
            }

            const auto& textRaw = _FindText(storeParameters);
            if (textRaw.empty())
            {
                KMP_LOG_ERROR("failed to find text with given parameters");
                return 0ULL;
            }

            const auto verticesBuffered = _TryAddTextBuffer(bufferSid, textRaw, font, viewportIter->second, storeParameters);
            if (verticesBuffered != 0ULL && setRender.has_value())
            {
                SetBufferRender(bufferSid, setRender.value());
            }

            return verticesBuffered;
        }}
        //--------------------------------------------------------------------------

        bool TextManager::RemoveBuffer(const StringID& bufferSid) KMP_PROFILING(ProfileLevelImportant)
        {
            SetBufferRender(bufferSid, false);
            return _buffers.erase(bufferSid) != 0;
        }}
        //--------------------------------------------------------------------------


        void TextManager::SetBufferRender(const StringID& bufferSid, bool render) KMP_PROFILING(ProfileLevelImportantVerbose)
        {
            const auto& bufferIter = _buffers.find(bufferSid);
            if (bufferIter == _buffers.cend())
            {
                return;
            }

            if (render)
            {
                const auto [iter, isAdded] = _renderData.bufferSids.insert(bufferSid);
                if (isAdded)
                {
                    _renderData._validity = TextRenderData::Validity::Invalid;
                }
            }
            else
            {
                const auto erased = (_renderData.bufferSids.erase(bufferSid) != 0);
                if (erased)
                {
                    _renderData._validity = TextRenderData::Validity::Invalid;
                }
            }
        }}
        //--------------------------------------------------------------------------

        void TextManager::SetBuffersRender(const Vector<StringID>& buffersSids, bool render)
        {
            for (const auto& bufferSid : buffersSids)
            {
                SetBufferRender(bufferSid, render);
            }
        }
        //--------------------------------------------------------------------------


        void TextManager::SetBufferViewportCoordinate(const StringID& bufferSid, const Math::ViewportCoordinate& coordinate) KMP_PROFILING(ProfileLevelMinor)
        {
            const auto& bufferIter = _buffers.find(bufferSid);
            if (bufferIter == _buffers.cend())
            {
                return;
            }

            if (bufferIter->second.parameters.coordinate.viewportCoordinate == coordinate)
            {
                KMP_LOG_INFO("parameter has not changed");
                return;
            }
            bufferIter->second.parameters.coordinate.viewportCoordinate = coordinate;

            bufferIter->second.state.upToDate = false;
            _UpdateRenderDataValidity(bufferSid);
        }}
        //--------------------------------------------------------------------------

        void TextManager::SetBufferViewportCoordinateLineAnchor(const StringID& bufferSid, const CoordinateLineAnchor& lineAnchor) KMP_PROFILING(ProfileLevelMinor)
        {
            const auto& bufferIter = _buffers.find(bufferSid);
            if (bufferIter == _buffers.cend())
            {
                return;
            }

            if (bufferIter->second.parameters.coordinate.anchor == lineAnchor)
            {
                KMP_LOG_INFO("parameter has not changed");
                return;
            }
            bufferIter->second.parameters.coordinate.anchor = lineAnchor;

            bufferIter->second.state.upToDate = false;
            _UpdateRenderDataValidity(bufferSid);
        }}
        //--------------------------------------------------------------------------

        void TextManager::SetBufferViewport(const StringID& bufferSid, const StringID& viewportSid) KMP_PROFILING(ProfileLevelMinor)
        {
            const auto& bufferIter = _buffers.find(bufferSid);
            if (bufferIter == _buffers.cend())
            {
                return;
            }

            if (bufferIter->second.parameters.viewportSid == viewportSid)
            {
                KMP_LOG_INFO("parameter has not changed");
                return;
            }
            bufferIter->second.parameters.viewportSid = viewportSid;

            bufferIter->second.state.upToDate = false;
            _UpdateRenderDataValidity(bufferSid);
        }}
        //--------------------------------------------------------------------------

        void TextManager::SetBufferColor(const StringID& bufferSid, const Colors::Color_8I& color) KMP_PROFILING(ProfileLevelMinor)
        {
            const auto& bufferIter = _buffers.find(bufferSid);
            if (bufferIter == _buffers.cend())
            {
                return;
            }

            if (bufferIter->second.parameters.color == color)
            {
                KMP_LOG_INFO("parameter has not changed");
                return;
            }
            bufferIter->second.parameters.color = color;

            bufferIter->second.state.upToDate = false;
            _UpdateRenderDataValidity(bufferSid);
        }}
        //--------------------------------------------------------------------------

        void TextManager::SetBufferFont(const StringID& bufferSid, const StringID& fontSid) KMP_PROFILING(ProfileLevelMinor)
        {
            const auto& bufferIter = _buffers.find(bufferSid);
            if (bufferIter == _buffers.cend())
            {
                return;
            }

            if (bufferIter->second.parameters.clusterParameters.fontSid == fontSid)
            {
                KMP_LOG_INFO("parameter has not changed");
                return;
            }
            bufferIter->second.parameters.clusterParameters.fontSid = fontSid;

            bufferIter->second.state.upToDate = false;
            _UpdateRenderDataValidity(bufferSid, "render data strictly invalid"_true);
        }}
        //--------------------------------------------------------------------------

        void TextManager::SetBufferLayerTag(const StringID& bufferSid, Int32 layerTag) KMP_PROFILING(ProfileLevelMinor)
        {
            const auto& bufferIter = _buffers.find(bufferSid);
            if (bufferIter == _buffers.cend())
            {
                return;
            }

            if (bufferIter->second.parameters.clusterParameters.layerTag == layerTag)
            {
                KMP_LOG_INFO("parameter has not changed");
                return;
            }
            bufferIter->second.parameters.clusterParameters.layerTag = layerTag;

            bufferIter->second.state.upToDate = false;
            _UpdateRenderDataValidity(bufferSid, "render data strictly invalid"_true);
        }}
        //--------------------------------------------------------------------------

        void TextManager::SetBufferPixelSize(const StringID& bufferSid, float pixelSize) KMP_PROFILING(ProfileLevelMinor)
        {
            const auto& bufferIter = _buffers.find(bufferSid);
            if (bufferIter == _buffers.cend())
            {
                return;
            }

            if (pixelSize <= 0.0f)
            {
                KMP_LOG_ERROR("cannot set pixel size less than 0");
                return;
            }

            if (bufferIter->second.parameters.pixelSize == pixelSize)
            {
                KMP_LOG_INFO("parameter has not changed");
                return;
            }
            bufferIter->second.parameters.pixelSize = pixelSize;

            const auto renderDataMarkStrictlyInvalid = _PreUpdateBuffer(bufferIter->second, bufferSid);
            _UpdateRenderDataValidity(bufferSid, renderDataMarkStrictlyInvalid);
        }}
        //--------------------------------------------------------------------------

        void TextManager::SetBufferLocalizedTextCount(const StringID& bufferSid, int count) KMP_PROFILING(ProfileLevelMinor)
        {
            const auto& bufferIter = _buffers.find(bufferSid);
            if (bufferIter == _buffers.cend())
            {
                return;
            }

            if (not std::holds_alternative<TextBufferLocalizationSource>(bufferIter->second.parameters.textSourceParameters))
            {
                return;
            }

            auto& textLocalizedParameters = std::get<TextBufferLocalizationSource>(bufferIter->second.parameters.textSourceParameters);
            if (textLocalizedParameters.count.has_value() && textLocalizedParameters.count.value() == count)
            {
                KMP_LOG_INFO("parameter has not changed");
                return;
            }
            textLocalizedParameters.count = count;

            const auto renderDataMarkStrictlyInvalid = _PreUpdateBuffer(bufferIter->second, bufferSid);
            _UpdateRenderDataValidity(bufferSid, renderDataMarkStrictlyInvalid);
        }}
        //--------------------------------------------------------------------------

        void TextManager::SetBufferText(const StringID& bufferSid, const String& text) KMP_PROFILING(ProfileLevelMinor)
        {
            const auto& bufferIter = _buffers.find(bufferSid);
            if (bufferIter == _buffers.cend())
            {
                return;
            }

            if (not std::holds_alternative<String>(bufferIter->second.parameters.textSourceParameters))
            {
                return;
            }

            auto& bufferText = std::get<String>(bufferIter->second.parameters.textSourceParameters);
            if (bufferText == text)
            {
                KMP_LOG_INFO("parameter has not changed");
                return;
            }
            bufferText = text;

            const auto renderDataMarkStrictlyInvalid = _PreUpdateBuffer(bufferIter->second, bufferSid);
            _UpdateRenderDataValidity(bufferSid, renderDataMarkStrictlyInvalid);
        }}
        //--------------------------------------------------------------------------

        void TextManager::SetBufferWidthConstraint(const StringID& bufferSid, float widthConstraint) KMP_PROFILING(ProfileLevelMinor)
        {
            const auto& bufferIter = _buffers.find(bufferSid);
            if (bufferIter == _buffers.cend())
            {
                return;
            }

            if (bufferIter->second.parameters.constraints.normalizedWidthConstraint == widthConstraint)
            {
                KMP_LOG_INFO("parameter has not changed");
                return;
            }
            bufferIter->second.parameters.constraints.normalizedWidthConstraint = widthConstraint;

            const auto renderDataMarkStrictlyInvalid = _PreUpdateBuffer(bufferIter->second, bufferSid);
            _UpdateRenderDataValidity(bufferSid, renderDataMarkStrictlyInvalid);
        }}
        //--------------------------------------------------------------------------

        void TextManager::SetBufferMaxLinesConstraint(const StringID& bufferSid, UInt32 maxLines) KMP_PROFILING(ProfileLevelMinor)
        {
            const auto& bufferIter = _buffers.find(bufferSid);
            if (bufferIter == _buffers.cend())
            {
                return;
            }

            if (bufferIter->second.parameters.constraints.maxLineCount == maxLines)
            {
                KMP_LOG_INFO("parameter has not changed");
                return;
            }
            bufferIter->second.parameters.constraints.maxLineCount = maxLines;

            const auto renderDataMarkStrictlyInvalid = _PreUpdateBuffer(bufferIter->second, bufferSid);
            _UpdateRenderDataValidity(bufferSid, renderDataMarkStrictlyInvalid);
        }}
        //--------------------------------------------------------------------------


        const Localization::TranslationStr& TextManager::_FindText(const TextBufferParameters& parameters) KMP_PROFILING(ProfileLevelImportantVerbose)
        {
            if (std::holds_alternative<String>(parameters.textSourceParameters))
            {
                return std::get<String>(parameters.textSourceParameters);
            }
            else if (std::holds_alternative<TextBufferLocalizationSource>(parameters.textSourceParameters))
            {
                const auto& textLocalizedParameters = std::get<TextBufferLocalizationSource>(parameters.textSourceParameters);
                return _FindText(textLocalizedParameters);
            }

            KMP_LOG_ERROR("text buffer source parameters type is unknown");
            return Localization::NoTranslation();
        }}
        //--------------------------------------------------------------------------

        const Localization::TranslationStr& TextManager::_FindText(const TextBufferLocalizationSource& parameters) KMP_PROFILING(ProfileLevelImportantVerbose)
        {
            if (parameters.translationType == Localization::TranslationType::Direct)
            {
                return _localizationManager.Translation(parameters.domainSid, parameters.sourceSid);
            }
            else if (parameters.translationType == Localization::TranslationType::Plural)
            {
                if (parameters.count == NullOptional)
                {
                    KMP_LOG_ERROR("cannot find text with plurality without count");
                    return Localization::NoTranslation();
                }

                return _localizationManager.TranslationPlural(parameters.domainSid, parameters.sourceSid, parameters.count.value());
            }
            else if (parameters.translationType == Localization::TranslationType::Contexted)
            {
                return _localizationManager.TranslationCtx(parameters.domainSid, parameters.sourceSid);
            }
            else if (parameters.translationType == Localization::TranslationType::ContextedPlural)
            {
                if (parameters.count == NullOptional)
                {
                    KMP_LOG_ERROR("cannot find text with plurality without count");
                    return Localization::NoTranslation();
                }

                return _localizationManager.TranslationPluralCtx(parameters.domainSid, parameters.sourceSid, parameters.count.value());
            }

            KMP_LOG_ERROR("unknown translation function type");
            return Localization::NoTranslation();
        }}
        //--------------------------------------------------------------------------

        SizeT TextManager::_TryAddTextBuffer(const StringID& bufferSid, const String& text, Nullable<const Font*> font, const Math::Rect2F& viewport, const TextBufferParameters& parameters) KMP_PROFILING(ProfileLevelImportant)
        {
            SizeT verticesBuffered = 0ULL;
            if (std::holds_alternative<TextBufferLocalizationSource>(parameters.textSourceParameters))
            {
                const auto& textLocalizedParameters = std::get<TextBufferLocalizationSource>(parameters.textSourceParameters);
                if (textLocalizedParameters.translationType == Localization::TranslationType::Plural ||
                    textLocalizedParameters.translationType == Localization::TranslationType::ContextedPlural)
                {
                    KMP_ASSERT(textLocalizedParameters.count.has_value());
                    const auto processedText = Localization::Functions::Format(text, textLocalizedParameters.count.value());
                    verticesBuffered = _AddTextBuffer(bufferSid, processedText, font, viewport, parameters);
                }
                else
                {
                    verticesBuffered = _AddTextBuffer(bufferSid, text, font, viewport, parameters);
                }
            }
            else if (std::holds_alternative<String>(parameters.textSourceParameters))
            {
                verticesBuffered = _AddTextBuffer(bufferSid, text, font, viewport, parameters);
            }
            else
            {
                KMP_LOG_ERROR("text buffer source parameters type is unknown");
                return 0ULL;
            }

            return verticesBuffered;
        }}
        //--------------------------------------------------------------------------

        SizeT TextManager::_AddTextBuffer(const StringID& bufferSid, const String& text, Nullable<const Font*> font, const Math::Rect2F& viewport, const TextBufferParameters& parameters) KMP_PROFILING(ProfileLevelImportantVerbose)
        {
            const auto wideText = Utils::NarrowToWide(Utils::Utf8ToNarrow(text));
            const auto glyphBuffer = font->GenerateGlyphBuffer(_state.locale, wideText, parameters.coordinate, viewport.size, _state.scale, parameters.pixelSize, parameters.color, parameters.constraints);
            _buffers[bufferSid] = TextBuffer{ _state, parameters, glyphBuffer };
            return glyphBuffer.glyphsVertices.size();
        }}
        //--------------------------------------------------------------------------

        void TextManager::_ResetRenderData()
        {
            _renderData._validity = TextRenderData::Validity::Valid;
            _renderData.clustersRanges.clear();
            _renderData.vertices.clear();
            _renderData.metrics.clear();
            _renderData.metrics.reserve(_renderData.bufferSids.size());
            _renderData.buffersRanges.clear();
            _renderData.buffersRanges.reserve(_renderData.bufferSids.size());
        }
        //--------------------------------------------------------------------------

        void TextManager::_PrepareClusters(Map<TextBufferClusterParameters, Vector<Pair<StringID, GlyphVerticesBufferPtr>>>& sortedVertices, bool forced) KMP_PROFILING(ProfileLevelImportantVerbose)
        {
            for (const auto& bufferSid : _renderData.bufferSids)
            {
                const auto& bufferIter = _buffers.find(bufferSid);
                if (bufferIter == _buffers.cend())
                {
                    continue;
                }

                auto& bufferEntry = bufferIter->second;
                if (bufferEntry.state != _state || forced)
                {
                    AddBuffer(bufferSid, bufferEntry.parameters, NullOptional, "replace"_true);
                }

                const auto& clusterParameters = bufferEntry.parameters.clusterParameters;
                auto vertexBufferTempIter = sortedVertices.find(clusterParameters);
                if (vertexBufferTempIter == sortedVertices.cend())
                {
                    auto [iter, hasEmplaced] = sortedVertices.emplace(clusterParameters, Vector<Pair<StringID, GlyphVerticesBufferPtr>>());
                    if (not hasEmplaced)
                    {
                        KMP_LOG_ERROR("failed to emplace clustered vertices buffer for font sid '{}', layer tag '{}'", clusterParameters.fontSid, clusterParameters.layerTag);
                        continue;
                    }

                    vertexBufferTempIter = iter;
                }

                vertexBufferTempIter->second.push_back({ bufferSid, &bufferEntry.buffer.glyphsVertices });
                _renderData.metrics[bufferSid] = bufferEntry.buffer.metrics;
                bufferEntry.renderDataSynced = true;
            }
        }}
        //--------------------------------------------------------------------------

        void TextManager::_FillRenderData(Map<TextBufferClusterParameters, Vector<Pair<StringID, GlyphVerticesBufferPtr>>>& sortedVertices) KMP_PROFILING(ProfileLevelImportantVerbose)
        {
            UInt32 clusterOffset = 0;
            UInt32 bufferOffset = 0;
            for (auto& [clusterParameters, bufferPtrs] : sortedVertices)
            {
                for (const auto& [bufferSid, bufferVerticesPtr] : bufferPtrs)
                {
                    KMP_ASSERT(bufferVerticesPtr);
                    Utils::AppendVectors(*bufferVerticesPtr, _renderData.vertices);

                    const auto bufferVertexCount = UInt32(bufferVerticesPtr->size());
                    _renderData.buffersRanges[bufferSid] = TextRenderBufferRange{ .vertexCount = bufferVertexCount, .vertexOffset = bufferOffset };
                    bufferOffset += bufferVertexCount;
                }

                const auto vertexCount = UInt32(_renderData.vertices.size()) - clusterOffset;
                _renderData.clustersRanges[clusterParameters] = TextRenderBufferRange{ .vertexCount = vertexCount, .vertexOffset = clusterOffset };
                clusterOffset += vertexCount;
            }
        }}
        //--------------------------------------------------------------------------

        void TextManager::_UpdateIndividualBuffers() KMP_PROFILING(ProfileLevelImportantVerbose)
        {
            for (const auto& bufferSid : _renderData.bufferSids)
            {
                const auto& bufferIter = _buffers.find(bufferSid);
                if (bufferIter == _buffers.cend())
                {
                    continue;
                }

                auto& bufferEntry = bufferIter->second;
                if (bufferEntry.state == _state && bufferEntry.renderDataSynced)
                {
                    continue;
                }

                const auto& bufferRangeIter = _renderData.buffersRanges.find(bufferSid);
                if (bufferRangeIter == _renderData.buffersRanges.cend())
                {
                    continue;
                }

                if (bufferEntry.state != _state)
                {
                    AddBuffer(bufferSid, bufferEntry.parameters, NullOptional, "replace"_true);
                }

                const auto& bufferRange = bufferRangeIter->second;
                std::memcpy(
                    _renderData.vertices.data() + bufferRange.vertexOffset,
                    bufferEntry.buffer.glyphsVertices.data(),
                    bufferEntry.buffer.glyphsVertices.size() * sizeof(GlyphVertex)
                );
                _renderData.metrics[bufferSid] = bufferEntry.buffer.metrics;
                bufferEntry.renderDataSynced = true;
            }
        }}
        //--------------------------------------------------------------------------

        void TextManager::_UpdateRenderDataValidity(const StringID& bufferSid, bool renderDataStrictlyInvalid /*= false*/)
        {
            if (_renderData.bufferSids.contains(bufferSid))
            {
                if (renderDataStrictlyInvalid)
                {
                    _renderData._validity = TextRenderData::Validity::Invalid;
                }
                else
                {
                    _renderData._validity = (_renderData._validity == TextRenderData::Validity::Invalid
                        ? TextRenderData::Validity::Invalid
                        : TextRenderData::Validity::BufferInvalid
                    );
                }
            }
        }
        //--------------------------------------------------------------------------

        bool TextManager::_PreUpdateBuffer(TextBuffer& buffer, const StringID& bufferSid)
        {
            buffer.renderDataSynced = false;
            const auto oldVerticesCount = buffer.buffer.glyphsVertices.size();
            const auto newVerticesCount = AddBuffer(bufferSid, buffer.parameters, NullOptional, "replace"_true);
            return oldVerticesCount != newVerticesCount;
        }
        //--------------------------------------------------------------------------
    }
}