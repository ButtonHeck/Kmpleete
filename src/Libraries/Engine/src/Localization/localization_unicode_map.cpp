#include "Kmpleete/Localization/localization_unicode_map.h"
#include "Kmpleete/Log/log.h"
#include "Kmpleete/Profile/profiler.h"


namespace Kmpleete
{
    namespace Localization
    {
        /*static*/ bool UnicodeMap::_initialized = false;
        /*static*/ HashMap<LocaleStrSID, CodepointVector> UnicodeMap::_localeCodepointRanges;


        /*static*/
        bool UnicodeMap::Initialize() KMP_PROFILING(ProfileLevelAlways)
        {
            if (_initialized)
            {
                KMP_LOG_WARN("already initialized");
                return true;
            }

            if (not _InitializeEn())
            {
                KMP_LOG_ERROR("failed to initialize codepoints vector for locale '{}'", LocaleEnUTF8Keyword);
                return false;
            }
            if (not _InitializeRu())
            {
                KMP_LOG_ERROR("failed to initialize codepoints vector for locale '{}'", LocaleRuUTF8Keyword);
                return false;
            }

            KMP_LOG_INFO("initialization completed");
            _initialized = true;

            return true;
        }}
        //--------------------------------------------------------------------------

        /*static*/
        const CodepointVector& UnicodeMap::GetCodepointVector(const LocaleStrSID& localeSid)
        {
            static const CodepointVector invalidVector{};
            
            if (not _localeCodepointRanges.contains(localeSid))
            {
                KMP_LOG_ERROR("cannot find codepoints for locale '{}'", localeSid);
                return invalidVector;
            }

            return _localeCodepointRanges[localeSid];
        }
        //--------------------------------------------------------------------------

        /*static*/
        bool UnicodeMap::_InitializeEn()
        {
            CodepointVector localeCodes;

            _addASCIITable(localeCodes);

            const auto [iterator, hasEmplaced] = _localeCodepointRanges.emplace(SidLocaleEnUTF8, localeCodes);
            return hasEmplaced;
        }
        //--------------------------------------------------------------------------

        /*static*/
        bool UnicodeMap::_InitializeRu()
        {
            CodepointVector localeCodes;

            _addASCIITable(localeCodes);

            static constexpr wchar_t cyrillicStart = 0x0410;
            static constexpr wchar_t cyrillicEnd = 0x044F;
            for (wchar_t c = cyrillicStart; c <= cyrillicEnd; c++)
            {
                localeCodes.push_back(c);
            }

            static constexpr wchar_t cyrillicCapitalIo = 0x0401;
            static constexpr wchar_t cyrillicSmallIo = 0x0451;
            localeCodes.push_back(cyrillicCapitalIo);
            localeCodes.push_back(cyrillicSmallIo);

            const auto [iterator, hasEmplaced] = _localeCodepointRanges.emplace(SidLocaleRuUTF8, localeCodes);
            return hasEmplaced;
        }
        //--------------------------------------------------------------------------

        /*static*/
        void UnicodeMap::_addASCIITable(CodepointVector& codepoints)
        {
            static constexpr wchar_t basicLatinCapitalLettersStart = 0x0041;
            static constexpr wchar_t basicLatinCapitalLettersEnd = 0x005A;
            // A-Z
            for (wchar_t c = basicLatinCapitalLettersStart; c <= basicLatinCapitalLettersEnd; c++)
            {
                codepoints.push_back(c);
            }

            static constexpr wchar_t basicLatinSmallLettersStart = 0x0061;
            static constexpr wchar_t basicLatinSmallLettersEnd = 0x007A;
            // a-z
            for (wchar_t c = basicLatinSmallLettersStart; c <= basicLatinSmallLettersEnd; c++)
            {
                codepoints.push_back(c);
            }

            static constexpr wchar_t basicLatinSymbolsStart = 0x0020;
            static constexpr wchar_t basicLatinSymbolsEnd = 0x0040;
            // whitespace, !"#$%&'()*+,-./0123456789:;<=>?@
            for (wchar_t c = basicLatinSymbolsStart; c <= basicLatinSymbolsEnd; c++)
            {
                codepoints.push_back(c);
            }

            static constexpr wchar_t basicLatinSymbols2Start = 0x005B;
            static constexpr wchar_t basicLatinSymbols2End = 0x0060;
            // backslash, []^_`
            for (wchar_t c = basicLatinSymbols2Start; c <= basicLatinSymbols2End; c++)
            {
                codepoints.push_back(c);
            }

            static constexpr wchar_t basicLatinSymbols3Start = 0x007B;
            static constexpr wchar_t basicLatinSymbols3End = 0x007E;
            // {|}~
            for (wchar_t c = basicLatinSymbols3Start; c <= basicLatinSymbols3End; c++)
            {
                codepoints.push_back(c);
            }
        }
        //--------------------------------------------------------------------------
    }
}