#pragma once

#include "Kmpleete/Base/kmpleete_api.h"
#include "Kmpleete/Base/types_aliases.h"
#include "Kmpleete/Base/string_id.h"
#include "Kmpleete/Base/platform.h"


namespace Kmpleete
{
    namespace Localization
    {
        static constexpr auto LocalesDirectory = "locale";

        static constexpr auto TranslateKeyword = "Translate";
        static constexpr auto TranslateCtxKeyword = "TranslateCtx";
        static constexpr auto TranslateDeferKeyword = "TranslateDefer";
        static constexpr auto TranslateCtxDeferKeyword = "TranslateCtxDefer";


#if defined (KMP_COMPILER_MSVC)
        static constexpr auto LocaleEnUTF8Keyword = "en_US.UTF-8";
        static constexpr auto LocaleRuUTF8Keyword = "ru_RU.UTF-8";
#else
        using namespace std::string_literals;
        static constexpr auto LocaleEnUTF8Keyword = "en_US.UTF-8"s;
        static constexpr auto LocaleRuUTF8Keyword = "ru_RU.UTF-8"s;
#endif

        static constexpr auto SidLocaleInvalid = static_cast<StringID>(0);
        static constexpr auto SidLocaleEnUTF8 = ToStringID(LocaleEnUTF8Keyword);
        static constexpr auto SidLocaleRuUTF8 = ToStringID(LocaleRuUTF8Keyword);


        static constexpr auto LocaleEnName = "English";
        static constexpr auto LocaleRuName = "Russian";
        static constexpr auto SupportedLocalesCount = 2;

        static constexpr auto SidTrInvalidLocale = static_cast<StringID>(0);
        static constexpr auto SidTrLocaleEnName = ToStringID(LocaleEnName);
        static constexpr auto SidTrLocaleRuName = ToStringID(LocaleRuName);
        static constexpr auto SidTrDomainEngine = ToStringID(KMP_TR_DOMAIN_ENGINE);


        using LocaleStr = String;
        using DomainStr = String;
        using ContextStr = String;
        using SourceStr = String;
        using TranslationStr = String;

        using LocaleStrSID = StringID;
        using DomainStrSID = StringID;
        using SourceStrSID = StringID;
        using TranslationStrSID = StringID;

        using Codepoint = wchar_t;
        using CodepointVector = Vector<Codepoint>;


        KMP_NODISCARD KMP_API LocaleStr GetLocaleFromAliasName(const LocaleStr& localeAlias);


        //! This defines what form of a word is used (plural or singular),
        //! moreover some languages may have multiple plural form, thus the engine
        //! includes at least two of them.
        enum PluralityForm
        {
            PluralityFormSingular,
            PluralityFormPlural1,
            PluralityFormPlural2,
            PluralityFormCount
        };
        //--------------------------------------------------------------------------

        //! Base class of plurality dispatcher that is responsible for checking what form a word should
        //! have based on the numeral used for this word 
        struct KMP_API PluralityFormDispatcher
        {
            KMP_NODISCARD virtual PluralityForm GetPluralityForm(int count) const noexcept = 0;
            KMP_NODISCARD virtual const Vector<Pair<int, PluralityForm>>& GetPluralityDistinctCounts() const noexcept = 0;
        };
        //--------------------------------------------------------------------------

        //! Dispatcher for English translations
        struct KMP_API PluralityFormDispatcherEn : public PluralityFormDispatcher
        {
            KMP_NODISCARD PluralityForm GetPluralityForm(int count) const noexcept override;
            KMP_NODISCARD const Vector<Pair<int, PluralityForm>>& GetPluralityDistinctCounts() const noexcept override;
        };
        //--------------------------------------------------------------------------

        //! Dispatcher for Russian translations
        struct KMP_API PluralityFormDispatcherRu : public PluralityFormDispatcher
        {
            KMP_NODISCARD PluralityForm GetPluralityForm(int count) const noexcept override;
            KMP_NODISCARD const Vector<Pair<int, PluralityForm>>& GetPluralityDistinctCounts() const noexcept override;
        };
        //--------------------------------------------------------------------------

        KMP_NODISCARD KMP_API const PluralityFormDispatcher& GetPluralityDispatcher(const LocaleStr& localeStr) noexcept;


        //! Enumeration of possible "Translation" function forms
        enum class TranslationType
        {
            Direct,
            Plural,
            Contexted,
            ContextedPlural
        };
        //--------------------------------------------------------------------------


        KMP_NODISCARD KMP_API const TranslationStr& NoTranslation() noexcept;
    }
}