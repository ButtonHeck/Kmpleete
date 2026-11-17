#include "Kmpleete/Graphics/Text/text_manager.h"


namespace Kmpleete
{
    namespace Graphics
    {
        TextManager::TextManager(const Assets::FontAssetManager& fontAssetManager, const Localization::LocalizationManager& localizationManager) noexcept
            : _fontAssetManager(fontAssetManager)
            , _localizationManager(localizationManager)
        {}
        //--------------------------------------------------------------------------
    }
}