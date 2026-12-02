#include "Kmpleete/Localization/localization_base.h"

#include <boost/algorithm/string.hpp>


namespace Kmpleete
{
    namespace Localization
    {
        LocaleStr GetLocaleFromAliasName(const LocaleStr& localeAlias)
        {
            static const LocaleStr EnUTF8Str = LocaleEnUTF8Keyword;
            static const LocaleStr RuUTF8Str = LocaleRuUTF8Keyword;

            if (boost::algorithm::istarts_with(EnUTF8Str, localeAlias) || localeAlias == LocaleEnName)
            {
                return EnUTF8Str;
            }
            else if (boost::algorithm::istarts_with(RuUTF8Str, localeAlias) || localeAlias == LocaleRuName)
            {
                return RuUTF8Str;
            }

            return localeAlias;
        }
        //--------------------------------------------------------------------------


        PluralityForm PluralityFormDispatcherEn::GetPluralityForm(int count) const noexcept
        {
            return count == 1 ? PluralityFormSingular : PluralityFormPlural1;
        }
        //--------------------------------------------------------------------------

        const Vector<Pair<int, PluralityForm>>& PluralityFormDispatcherEn::GetPluralityDistinctCounts() const noexcept
        {
            static Vector<Pair<int, PluralityForm>> counts{{
                { 0, PluralityFormPlural1 },
                { 1, PluralityFormSingular }
            }};
            return counts;
        }
        //--------------------------------------------------------------------------


        PluralityForm PluralityFormDispatcherRu::GetPluralityForm(int count) const noexcept
        {
            if ((count % 10 == 1) && (count % 100 != 11))
            {
                return PluralityFormSingular;
            }
            else if ((count % 10 >= 2) && (count % 10 <= 4) && ((count % 100 < 10) || (count % 100 >= 20)))
            {
                return PluralityFormPlural1;
            }
            else
            {
                return PluralityFormPlural2;
            }
        }
        //--------------------------------------------------------------------------

        const Vector<Pair<int, PluralityForm>>& PluralityFormDispatcherRu::GetPluralityDistinctCounts() const noexcept
        {
            static Vector<Pair<int, PluralityForm>> counts{{
                { 0, PluralityFormPlural2 },
                { 1, PluralityFormSingular },
                { 2, PluralityFormPlural1 }
            }};
            return counts;
        }
        //--------------------------------------------------------------------------


        const PluralityFormDispatcher& GetPluralityDispatcher(const LocaleStr& localeStr) noexcept
        {
            static constexpr PluralityFormDispatcherEn pluralFormIndexGeneratorEn;
            static constexpr PluralityFormDispatcherRu pluralFormIndexGeneratorRu;

            if (localeStr == LocaleEnUTF8Keyword)
            {
                return pluralFormIndexGeneratorEn;
            }
            else if (localeStr == LocaleRuUTF8Keyword)
            {
                return pluralFormIndexGeneratorRu;
            }

            return pluralFormIndexGeneratorEn;
        }
        //--------------------------------------------------------------------------


        const TranslationStr& NoTranslation() noexcept
        {
            static const auto noTranslation = TranslationStr("");
            return noTranslation;
        }
        //--------------------------------------------------------------------------
    }
}