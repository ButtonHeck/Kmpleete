#include "Kmpleete/Graphics/Text/text_manager.h"
#include "Kmpleete/Core/assertion.h"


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
    }
}