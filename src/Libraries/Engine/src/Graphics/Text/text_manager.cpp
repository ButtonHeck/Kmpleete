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
                _staticRenderData._validity = RenderDataValidity::Invalid;
                _dynamicRenderData.renderData._validity = RenderDataValidity::Invalid;
            }
        }
        //--------------------------------------------------------------------------

        void TextManager::SetScale(float scale)
        {
            if (_state.scale != scale)
            {
                _state.scale = scale;
                _staticRenderData._validity = RenderDataValidity::Invalid;
                _dynamicRenderData.renderData._validity = RenderDataValidity::Invalid;
            }
        }
        //--------------------------------------------------------------------------

        void TextManager::Update(bool forced /*= false*/) KMP_PROFILING(ProfileLevelImportant)
        {
            if (UpdateStaticRenderData(forced))
            {
                Events::QueueEvent(CreateUPtr<Events::TextStaticRenderDataChangeEvent>(_staticRenderData.vertices.size() * sizeof(GlyphVertex)));
            }
            if (UpdateDynamicRenderData(forced))
            {
                Events::QueueEvent(CreateUPtr<Events::TextDynamicRenderDataChangeEvent>(_dynamicRenderData.renderData.vertices.size() * sizeof(GlyphVertex)));
            }
        }}
        //--------------------------------------------------------------------------

        bool TextManager::UpdateStaticRenderData(bool forced /*= false*/) KMP_PROFILING(ProfileLevelImportantVerbose)
        {
            if (_staticRenderData._validity == RenderDataValidity::Valid && not forced)
            {
                return false;
            }

            if (_staticRenderData._validity == RenderDataValidity::Invalid || forced)
            {
                _ResetStaticRenderData();
                Map<TextBufferClusterParameters, Vector<Pair<StringID, GlyphVerticesBufferPtr>>> sortedVertices;
                _PrepareClusters(_staticRenderData, sortedVertices, forced);
                _FillStaticRenderData(sortedVertices);
            }
            else
            {
                _UpdateIndividualBuffers(_staticRenderData);
            }

            return true;
        }}
        //--------------------------------------------------------------------------

        bool TextManager::UpdateDynamicRenderData(bool forced /*= false*/) KMP_PROFILING(ProfileLevelImportantVerbose)
        {
            if (_dynamicRenderData.renderData._validity == RenderDataValidity::Valid && not forced)
            {
                return false;
            }

            if (_dynamicRenderData.renderData._validity == RenderDataValidity::Invalid || forced)
            {
                _ResetDynamicRenderData();
                Map<TextBufferClusterParameters, Vector<Pair<StringID, GlyphVerticesBufferPtr>>> sortedVertices;
                _PrepareClusters(_dynamicRenderData.renderData, sortedVertices, forced);
                _FillDynamicRenderData(sortedVertices);
            }
            else
            {
                _UpdateIndividualBuffers(_dynamicRenderData.renderData);
            }

            return true;
        }}
        //--------------------------------------------------------------------------


        BufferLayout TextManager::GetTextBufferLayout(UInt32 baseLocation /*= 0*/) const noexcept
        {
            return BufferLayout{ BufferElement(ShaderDataType::Float2, baseLocation),
                                 BufferElement(ShaderDataType::Float2, baseLocation + 1),
                                 BufferElement(ShaderDataType::Float4Packed8UNorm, baseLocation + 2)
            };
        }
        //--------------------------------------------------------------------------

        const StaticTextRenderData& TextManager::GetStaticTextRenderData() const noexcept
        {
            return _staticRenderData;
        }
        //--------------------------------------------------------------------------

        const DynamicTextRenderData& TextManager::GetDynamicTextRenderData() const noexcept
        {
            return _dynamicRenderData;
        }
        //--------------------------------------------------------------------------


        SizeT TextManager::AddBuffer(const StringID& bufferSid, const TextBufferParameters& parameters, Optional<bool> setRender /*= true*/, bool replace /*= false*/) KMP_PROFILING(ProfileLevelImportant)
        {
            TextBufferParameters storeParameters = parameters;
            const auto* fontAsset = &_fontAssetManager.GetAsset(storeParameters.clusterParameters.fontSid);
            const auto fontAssetSid = fontAsset->GetStringID();
            if (fontAssetSid != storeParameters.clusterParameters.fontSid)
            {
                KMP_LOG_WARN("font with sid '{}' not found, default will be used", parameters.clusterParameters.fontSid);
                storeParameters.clusterParameters.fontSid = fontAssetSid;
            }
            const auto* font = &fontAsset->GetFont();

            if (storeParameters.usage == TextBufferUsage::Dynamic)
            {
                storeParameters.clusterParameters.layerTag = bufferSid;
            }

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
            if (setRender.has_value())
            {
                SetBufferRender(bufferSid, setRender.value());
            }

            if (storeParameters.usage == TextBufferUsage::Dynamic && not _dynamicTransforms.contains(bufferSid))
            {
                _dynamicTransforms[bufferSid] = Math::IdentityMatrix;
            }

            return verticesBuffered;
        }}
        //--------------------------------------------------------------------------

        Nullable<const TextBuffer*> TextManager::GetBuffer(const StringID& bufferSid) const noexcept
        {
            const auto& bufferIter = _buffers.find(bufferSid);
            if (bufferIter != _buffers.cend())
            {
                return &bufferIter->second;
            }

            return nullptr;
        }
        //--------------------------------------------------------------------------

        bool TextManager::RemoveBuffer(const StringID& bufferSid) KMP_PROFILING(ProfileLevelImportant)
        {
            SetBufferRender(bufferSid, false);
            _dynamicTransforms.erase(bufferSid);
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

            auto& renderData = bufferIter->second.parameters.usage == TextBufferUsage::Static ? _staticRenderData : _dynamicRenderData.renderData;
            if (render)
            {
                const auto [iter, isAdded] = renderData.bufferSids.insert(bufferSid);
                if (isAdded)
                {
                    renderData._validity = RenderDataValidity::Invalid;
                }
            }
            else
            {
                const auto erased = (renderData.bufferSids.erase(bufferSid) != 0);
                if (erased)
                {
                    renderData._validity = RenderDataValidity::Invalid;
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
                return;
            }
            bufferIter->second.parameters.coordinate.viewportCoordinate = coordinate;

            bufferIter->second.state.upToDate = false;
            _UpdateRenderDataValidity(bufferSid, bufferIter->second.parameters.usage);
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
                return;
            }
            bufferIter->second.parameters.coordinate.anchor = lineAnchor;

            bufferIter->second.state.upToDate = false;
            _UpdateRenderDataValidity(bufferSid, bufferIter->second.parameters.usage);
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
                return;
            }
            bufferIter->second.parameters.color = color;

            bufferIter->second.state.upToDate = false;
            _UpdateRenderDataValidity(bufferSid, bufferIter->second.parameters.usage);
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
                return;
            }
            bufferIter->second.parameters.viewportSid = viewportSid;

            bufferIter->second.state.upToDate = false;
            _UpdateRenderDataValidity(bufferSid, bufferIter->second.parameters.usage, "render data strictly invalid"_true);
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
                return;
            }
            bufferIter->second.parameters.clusterParameters.fontSid = fontSid;

            bufferIter->second.state.upToDate = false;
            _UpdateRenderDataValidity(bufferSid, bufferIter->second.parameters.usage, "render data strictly invalid"_true);
        }}
        //--------------------------------------------------------------------------

        void TextManager::SetBufferLayerTag(const StringID& bufferSid, const StringID& layerTag) KMP_PROFILING(ProfileLevelMinor)
        {
            const auto& bufferIter = _buffers.find(bufferSid);
            if (bufferIter == _buffers.cend())
            {
                return;
            }

            if (bufferIter->second.parameters.usage == TextBufferUsage::Dynamic)
            {
                KMP_LOG_WARN("settings layer tag to dynamic buffer is prohibited");
                return;
            }

            if (bufferIter->second.parameters.clusterParameters.layerTag == layerTag)
            {
                return;
            }
            bufferIter->second.parameters.clusterParameters.layerTag = layerTag;

            bufferIter->second.state.upToDate = false;
            _UpdateRenderDataValidity(bufferSid, bufferIter->second.parameters.usage, "render data strictly invalid"_true);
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
                return;
            }
            bufferIter->second.parameters.pixelSize = pixelSize;

            const auto renderDataMarkStrictlyInvalid = _PreUpdateBuffer(bufferIter->second, bufferSid);
            _UpdateRenderDataValidity(bufferSid, bufferIter->second.parameters.usage, renderDataMarkStrictlyInvalid);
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
                return;
            }
            textLocalizedParameters.count = count;

            const auto renderDataMarkStrictlyInvalid = _PreUpdateBuffer(bufferIter->second, bufferSid);
            _UpdateRenderDataValidity(bufferSid, bufferIter->second.parameters.usage, renderDataMarkStrictlyInvalid);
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
                return;
            }
            bufferText = text;

            const auto renderDataMarkStrictlyInvalid = _PreUpdateBuffer(bufferIter->second, bufferSid);
            _UpdateRenderDataValidity(bufferSid, bufferIter->second.parameters.usage, renderDataMarkStrictlyInvalid);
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
                return;
            }
            bufferIter->second.parameters.constraints.normalizedWidthConstraint = widthConstraint;

            const auto renderDataMarkStrictlyInvalid = _PreUpdateBuffer(bufferIter->second, bufferSid);
            _UpdateRenderDataValidity(bufferSid, bufferIter->second.parameters.usage, renderDataMarkStrictlyInvalid);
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
                return;
            }
            bufferIter->second.parameters.constraints.maxLineCount = maxLines;

            const auto renderDataMarkStrictlyInvalid = _PreUpdateBuffer(bufferIter->second, bufferSid);
            _UpdateRenderDataValidity(bufferSid, bufferIter->second.parameters.usage, renderDataMarkStrictlyInvalid);
        }}
        //--------------------------------------------------------------------------


        const Math::Mat4& TextManager::GetBufferTransform(const StringID& bufferSid) const noexcept
        {
            const auto& transformIter = _dynamicTransforms.find(bufferSid);
            if (transformIter == _dynamicTransforms.cend())
            {
                return Math::IdentityMatrix;
            }

            return transformIter->second;
        }
        //--------------------------------------------------------------------------

        UInt32 TextManager::GetBufferTransformIndex(const StringID& bufferSid) const noexcept
        {
            const auto transformIndexIter = _dynamicRenderData.bufferTransformIndices.find(bufferSid);
            if (transformIndexIter != _dynamicRenderData.bufferTransformIndices.cend())
            {
                return transformIndexIter->second;
            }

            return InvalidBufferTransformIndex;
        }
        //--------------------------------------------------------------------------

        void TextManager::SetBufferTransform(const StringID& bufferSid, const Math::Mat4& transform)
        {
            const auto& bufferIter = _buffers.find(bufferSid);
            if (bufferIter == _buffers.cend())
            {
                return;
            }

            if (bufferIter->second.parameters.usage != TextBufferUsage::Dynamic)
            {
                return;
            }

            KMP_ASSERT(_dynamicTransforms.contains(bufferSid));
            _dynamicTransforms[bufferSid] = transform;

            if (not _dynamicRenderData.renderData.bufferSids.contains(bufferSid))
            {
                return;
            }

            const auto& transformIndexIter = _dynamicRenderData.bufferTransformIndices.find(bufferSid);
            if (transformIndexIter == _dynamicRenderData.bufferTransformIndices.cend())
            {
                return;
            }

            _dynamicRenderData.transforms[transformIndexIter->second] = transform;
        }
        //--------------------------------------------------------------------------


        const Localization::TranslationStr& TextManager::_FindText(const TextBufferParameters& parameters) const KMP_PROFILING(ProfileLevelImportantVerbose)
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

        const Localization::TranslationStr& TextManager::_FindText(const TextBufferLocalizationSource& parameters) const KMP_PROFILING(ProfileLevelImportantVerbose)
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


        void TextManager::_ResetRenderData(StaticTextRenderData& renderData)
        {
            renderData._validity = RenderDataValidity::Valid;
            renderData.clustersRanges.clear();
            renderData.vertices.clear();
            renderData.metrics.clear();
            renderData.metrics.reserve(renderData.bufferSids.size());
            renderData.buffersRanges.clear();
            renderData.buffersRanges.reserve(renderData.bufferSids.size());
        }
        //--------------------------------------------------------------------------

        void TextManager::_ResetStaticRenderData()
        {
            _ResetRenderData(_staticRenderData);
        }
        //--------------------------------------------------------------------------

        void TextManager::_ResetDynamicRenderData()
        {
            _ResetRenderData(_dynamicRenderData.renderData);
            _dynamicRenderData.SetTransformsToDefault();
            _dynamicRenderData.bufferTransformIndices.clear();
            _dynamicRenderData.bufferTransformIndices.reserve(_dynamicRenderData.renderData.bufferSids.size());
        }
        //--------------------------------------------------------------------------

        void TextManager::_PrepareClusters(StaticTextRenderData& renderData, Map<TextBufferClusterParameters, Vector<Pair<StringID, GlyphVerticesBufferPtr>>>& sortedVertices, bool forced) KMP_PROFILING(ProfileLevelImportantVerbose)
        {
            for (const auto& bufferSid : renderData.bufferSids)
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
                renderData.metrics[bufferSid] = bufferEntry.buffer.metrics;
                bufferEntry.renderDataSynced = true;
            }
        }}
        //--------------------------------------------------------------------------

        void TextManager::_FillStaticRenderData(Map<TextBufferClusterParameters, Vector<Pair<StringID, GlyphVerticesBufferPtr>>>& sortedVertices) KMP_PROFILING(ProfileLevelImportantVerbose)
        {
            UInt32 clusterOffset = 0;
            UInt32 bufferOffset = 0;
            for (auto& [clusterParameters, bufferPtrs] : sortedVertices)
            {
                for (const auto& [bufferSid, bufferVerticesPtr] : bufferPtrs)
                {
                    KMP_ASSERT(bufferVerticesPtr);
                    Utils::AppendVectors(*bufferVerticesPtr, _staticRenderData.vertices);

                    const auto bufferVertexCount = UInt32(bufferVerticesPtr->size());
                    _staticRenderData.buffersRanges[bufferSid] = TextRenderBufferRange{ .vertexCount = bufferVertexCount, .vertexOffset = bufferOffset };
                    bufferOffset += bufferVertexCount;
                }

                const auto vertexCount = UInt32(_staticRenderData.vertices.size()) - clusterOffset;
                _staticRenderData.clustersRanges[clusterParameters] = TextRenderBufferRange{ .vertexCount = vertexCount, .vertexOffset = clusterOffset };
                clusterOffset += vertexCount;
            }
        }}
        //--------------------------------------------------------------------------

        void TextManager::_FillDynamicRenderData(Map<TextBufferClusterParameters, Vector<Pair<StringID, GlyphVerticesBufferPtr>>>& sortedVertices) KMP_PROFILING(ProfileLevelImportantVerbose)
        {
            UInt32 clusterOffset = 0;
            UInt32 bufferOffset = 0;
            UInt32 bufferTransformIndex = 0;
            for (auto& [clusterParameters, bufferPtrs] : sortedVertices)
            {
                for (const auto& [bufferSid, bufferVerticesPtr] : bufferPtrs)
                {
                    KMP_ASSERT(bufferVerticesPtr);
                    Utils::AppendVectors(*bufferVerticesPtr, _dynamicRenderData.renderData.vertices);

                    const auto bufferVertexCount = UInt32(bufferVerticesPtr->size());
                    _dynamicRenderData.renderData.buffersRanges[bufferSid] = TextRenderBufferRange{ .vertexCount = bufferVertexCount, .vertexOffset = bufferOffset };
                    bufferOffset += bufferVertexCount;

                    const auto transformIter = _dynamicTransforms.find(bufferSid);
                    if (transformIter != _dynamicTransforms.cend() && (bufferTransformIndex + 1 < MaxDynamicBuffersRenderCount))
                    {
                        const auto& bufferTransform = transformIter->second;
                        _dynamicRenderData.transforms[bufferTransformIndex] = bufferTransform;
                        _dynamicRenderData.bufferTransformIndices[bufferSid] = bufferTransformIndex;
                        ++bufferTransformIndex;
                    }
                    else
                    {
                        _dynamicRenderData.transforms[bufferTransformIndex] = Math::IdentityMatrix;
                        _dynamicRenderData.bufferTransformIndices[bufferSid] = bufferTransformIndex;
                    }
                }

                const auto vertexCount = UInt32(_dynamicRenderData.renderData.vertices.size()) - clusterOffset;
                _dynamicRenderData.renderData.clustersRanges[clusterParameters] = TextRenderBufferRange{ .vertexCount = vertexCount, .vertexOffset = clusterOffset };
                clusterOffset += vertexCount;
            }
        }}
        //--------------------------------------------------------------------------

        void TextManager::_UpdateIndividualBuffers(StaticTextRenderData& renderData) KMP_PROFILING(ProfileLevelImportantVerbose)
        {
            for (const auto& bufferSid : renderData.bufferSids)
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

                const auto& bufferRangeIter = renderData.buffersRanges.find(bufferSid);
                if (bufferRangeIter == renderData.buffersRanges.cend())
                {
                    continue;
                }

                if (bufferEntry.state != _state)
                {
                    AddBuffer(bufferSid, bufferEntry.parameters, NullOptional, "replace"_true);
                }

                const auto& bufferRange = bufferRangeIter->second;
                const auto vertexCount = bufferEntry.buffer.glyphsVertices.size();
                KMP_ASSERT(vertexCount == bufferRange.vertexCount);

                std::memcpy(
                    renderData.vertices.data() + bufferRange.vertexOffset,
                    bufferEntry.buffer.glyphsVertices.data(),
                    vertexCount * sizeof(GlyphVertex)
                );
                renderData.metrics[bufferSid] = bufferEntry.buffer.metrics;
                bufferEntry.renderDataSynced = true;
            }

            renderData._validity = RenderDataValidity::Valid;
        }}
        //--------------------------------------------------------------------------

        void TextManager::_UpdateRenderDataValidity(const StringID& bufferSid, TextBufferUsage usage, bool renderDataStrictlyInvalid /*= false*/)
        {
            auto& renderData = usage == TextBufferUsage::Static ? _staticRenderData : _dynamicRenderData.renderData;
            if (renderData.bufferSids.contains(bufferSid))
            {
                if (renderDataStrictlyInvalid)
                {
                    renderData._validity = RenderDataValidity::Invalid;
                }
                else
                {
                    renderData._validity = (renderData._validity == RenderDataValidity::Invalid
                        ? RenderDataValidity::Invalid
                        : RenderDataValidity::BufferInvalid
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