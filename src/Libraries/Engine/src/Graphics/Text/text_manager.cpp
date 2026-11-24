#include "Kmpleete/Graphics/Text/text_manager.h"
#include "Kmpleete/Core/assertion.h"
#include "Kmpleete/Localization/localization_base.h"
#include "Kmpleete/Localization/localization_translator.h"
#include "Kmpleete/Utils/string_utils.h"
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

        bool TextManager::AddTextBuffer(const ClusterID& clusterId, const StringID& bufferId, const BufferParameters& parameters, bool replace /*= false*/) KMP_PROFILING(ProfileLevelImportant)
        {
            auto buffersIter = _buffers.find(clusterId);
            if (buffersIter == _buffers.end())
            {
                auto [iterator, hasEmplaced] = _buffers.emplace(clusterId, HashMap<StringID, BufferEntry>());
                if (not hasEmplaced)
                {
                    KMP_LOG_ERROR("failed to add text buffer storage for cluster '{}'", clusterId);
                    return false;
                }

                buffersIter = iterator;
            }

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

            auto& buffers = buffersIter->second;
            if (buffers.contains(bufferId) && not replace)
            {
                KMP_LOG_WARN("text buffer '{}' already added", bufferId);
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
                _AddTextBuffer(buffers, bufferId, processedText, font, viewportIter->second, parameters);
            }
            else
            {
                _AddTextBuffer(buffers, bufferId, textRaw, font, viewportIter->second, parameters);
            }

            return true;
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

        void TextManager::_AddTextBuffer(HashMap<StringID, BufferEntry>& buffers, const StringID& bufferId, const String& text, 
                                         Nullable<const Font*> font, const Math::Rect2F& viewport, const BufferParameters& parameters) const KMP_PROFILING(ProfileLevelImportantVerbose)
        {
            const auto wideText = Utils::NarrowToWide(Utils::Utf8ToNarrow(text));
            const auto verticesBuffer = font->GenerateTextVertices(_state.locale, wideText, parameters.viewportCoordinate, viewport.size, parameters.scale, parameters.pixelSize);
            buffers[bufferId] = BufferEntry{ _state, parameters, verticesBuffer };
        }}
        //--------------------------------------------------------------------------
    }
}