#pragma once

#include "Kmpleete/Base/kmpleete_api.h"
#include "Kmpleete/Base/types_aliases.h"
#include "Kmpleete/Localization/localization_base.h"


namespace Kmpleete
{
    namespace Localization
    {
        //! Mapping of locales to the sets of Unicode codepoints required to render text in
        //! them, used to build the corresponding font atlases. Initialize must be called once
        //! at startup to populate the per-locale codepoint ranges (the basic Latin table for
        //! the English locale, extended with the Cyrillic range for the Russian one);
        //! GetCodepointVector then returns the codepoints for the requested locale, or an
        //! empty vector if the locale is unknown.
        //! @see localization_base.h
        class KMP_API UnicodeMap
        {
            KMP_DISABLE_COPY_MOVE(UnicodeMap)

        public:
            KMP_NODISCARD static bool Initialize();

            KMP_NODISCARD static const CodepointVector& GetCodepointVector(const LocaleStrSID& localeSid);

        private:
            KMP_NODISCARD static bool _InitializeEn();
            KMP_NODISCARD static bool _InitializeRu();

            static void _addASCIITable(CodepointVector& codepoints);
            
        private:
            static bool _initialized;
            static HashMap<LocaleStrSID, CodepointVector> _localeCodepointRanges;
        };
        //--------------------------------------------------------------------------
    }
}