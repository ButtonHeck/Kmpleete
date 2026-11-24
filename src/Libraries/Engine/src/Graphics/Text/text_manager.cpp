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


namespace Kmpleete
{
    namespace Graphics
    {
        TextManager::TextManager(const Assets::FontAssetManager& fontAssetManager, const Localization::LocalizationManager& localizationManager, const HashMap<StringID, Math::Rect2F>& viewports) noexcept
            : _fontAssetManager(fontAssetManager)
            , _localizationManager(localizationManager)
            , _viewports(viewports)
            , _state({ _localizationManager.GetLocaleSID(), &_fontAssetManager.GetAsset(Assets::FontAssetManager::DefaultFontSID).GetFont() })
        {
            KMP_ASSERT(_state.font);
        }
        //--------------------------------------------------------------------------

        void TextManager::SelectFont(const StringID& fontSid)
        {
            _state.font = &_fontAssetManager.GetAsset(fontSid).GetFont();
        }
        //--------------------------------------------------------------------------

        void TextManager::ProcessLocaleChange(const Localization::LocaleStrSID& localeSid)
        {
            _state.locale = localeSid;
        }
        //--------------------------------------------------------------------------

        void TextManager::Update()
        {
            if (not _renderData._dirty)
            {
                return;
            }

            UpdateRenderData();
        }
        //--------------------------------------------------------------------------

        void TextManager::UpdateRenderData(bool forced /*= false*/) KMP_PROFILING(ProfileLevelImportant)
        {
            _renderData._dirty = false;
            _renderData.vertices.clear();
            _renderData.boundingBoxes.clear();
            _renderData.boundingBoxes.reserve(_renderData.bufferSids.size());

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
                    AddTextBuffer(bufferSid, bufferEntry.parameters, "replace"_true);
                }

                Utils::AppendVectors(bufferEntry.buffer.vertices, _renderData.vertices);
                _renderData.boundingBoxes.push_back(bufferEntry.buffer.boundingBox);
            }

            Events::QueueEvent(CreateUPtr<Events::TextRenderDataChangeEvent>());
        }}
        //--------------------------------------------------------------------------

        const TextManager::RenderData& TextManager::GetRenderData() const noexcept
        {
            return _renderData;
        }
        //--------------------------------------------------------------------------

        bool TextManager::AddTextBuffer(const StringID& bufferSid, const BufferParameters& parameters, bool replace /*= false*/) KMP_PROFILING(ProfileLevelImportant)
        {
            const auto* font = _state.font;
            if (not font)
            {
                KMP_LOG_ERROR("current font is nullptr");
                return false;
            }
            const auto viewportIter = _viewports.find(parameters.viewportSid);
            if (viewportIter == _viewports.cend())
            {
                KMP_LOG_ERROR("viewport '{}' is not found", parameters.viewportSid);
                return false;
            }

            if (_buffers.contains(bufferSid) && not replace)
            {
                KMP_LOG_WARN("text buffer '{}' already added", bufferSid);
                return false;
            }

            const auto& textRaw = _FindText(parameters);
            if (textRaw.empty())
            {
                KMP_LOG_ERROR("failed to find text with given parameters");
                return false;
            }

            if (parameters.translationType == Localization::TranslationType::Plural ||
                parameters.translationType == Localization::TranslationType::ContextedPlural)
            {
                KMP_ASSERT(parameters.translationCount.has_value());
                const auto processedText = Localization::Functions::Format(textRaw, parameters.translationCount.value());
                _AddTextBuffer(bufferSid, processedText, font, viewportIter->second, parameters);
            }
            else
            {
                _AddTextBuffer(bufferSid, textRaw, font, viewportIter->second, parameters);
            }

            return true;
        }}
        //--------------------------------------------------------------------------

        bool TextManager::RemoveTextBuffer(const StringID& bufferSid) KMP_PROFILING(ProfileLevelImportant)
        {
            return _buffers.erase(bufferSid) != 0;
        }}
        //--------------------------------------------------------------------------

        void TextManager::SetRender(const StringID& bufferSid, bool render) KMP_PROFILING(ProfileLevelImportantVerbose)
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
                    _renderData._dirty = true;
                }
            }
            else
            {
                _renderData._dirty |= (_renderData.bufferSids.erase(bufferSid) != 0);
            }
        }}
        //--------------------------------------------------------------------------

        const Localization::TranslationStr& TextManager::_FindText(const BufferParameters& parameters) KMP_PROFILING(ProfileLevelImportantVerbose)
        {
            if (parameters.translationType == Localization::TranslationType::Direct)
            {
                return _localizationManager.Translation(parameters.translationDomainSid, parameters.translationSourceSid);
            }
            else if (parameters.translationType == Localization::TranslationType::Plural)
            {
                if (parameters.translationCount == NullOptional)
                {
                    KMP_LOG_ERROR("cannot find text with plurality without count");
                    return Localization::NoTranslation();
                }

                return _localizationManager.TranslationPlural(parameters.translationDomainSid, parameters.translationSourceSid, parameters.translationCount.value());
            }
            else if (parameters.translationType == Localization::TranslationType::Contexted)
            {
                return _localizationManager.TranslationCtx(parameters.translationDomainSid, parameters.translationSourceSid);
            }
            else if (parameters.translationType == Localization::TranslationType::ContextedPlural)
            {
                if (parameters.translationCount == NullOptional)
                {
                    KMP_LOG_ERROR("cannot find text with plurality without count");
                    return Localization::NoTranslation();
                }

                return _localizationManager.TranslationPluralCtx(parameters.translationDomainSid, parameters.translationSourceSid, parameters.translationCount.value());
            }
            else
            {
                KMP_LOG_ERROR("unknown translation function type");
                return Localization::NoTranslation();
            }
        }}
        //--------------------------------------------------------------------------

        void TextManager::_AddTextBuffer(const StringID& bufferSid, const String& text, Nullable<const Font*> font, const Math::Rect2F& viewport, const BufferParameters& parameters) KMP_PROFILING(ProfileLevelImportantVerbose)
        {
            const auto wideText = Utils::NarrowToWide(Utils::Utf8ToNarrow(text));
            const auto verticesBuffer = font->GenerateTextVertices(_state.locale, wideText, parameters.viewportCoordinate, viewport.size, parameters.scale, parameters.pixelSize);
            _buffers[bufferSid] = BufferEntry{ _state, parameters, verticesBuffer };
        }}
        //--------------------------------------------------------------------------
    }
}