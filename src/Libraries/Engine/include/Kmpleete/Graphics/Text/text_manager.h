#pragma once

#include "Kmpleete/Base/kmpleete_api.h"
#include "Kmpleete/Assets/font_asset_manager.h"
#include "Kmpleete/Localization/localization_manager.h"


namespace Kmpleete
{
    namespace Graphics
    {
        //! TODO: comments
        class KMP_API TextManager
        {
            KMP_DISABLE_COPY_MOVE(TextManager)

        public:
            TextManager(const Assets::FontAssetManager& fontAssetManager, const Localization::LocalizationManager& localizationManager) noexcept;

        private:
            const Assets::FontAssetManager& _fontAssetManager;
            const Localization::LocalizationManager& _localizationManager;
        };
        //--------------------------------------------------------------------------
    }
}