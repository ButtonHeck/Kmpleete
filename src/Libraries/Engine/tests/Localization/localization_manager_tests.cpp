#include "Kmpleete/Filesystem/filesystem.h"
#include "Kmpleete/Utils/string_utils.h"
#include "Kmpleete/Base/string_id.h"
#include "Kmpleete/Localization/localization_base.h"
#include "Kmpleete/Localization/localization_manager.h"
#include "Kmpleete/Localization/localization_translator.h"

#include <catch2/catch_test_macros.hpp>


using namespace Kmpleete; // for _sid literal and Utils
using namespace Kmpleete::Localization;
static constexpr auto SidTrDomainTests = ToStringID(KMP_TR_DOMAIN_TESTS);


TEST_CASE("Locale tests", "[localization][locale]")
{
    bool ok = true;

    // Before any locale handling
    auto localeC = std::setlocale(LC_ALL, NULL);
    REQUIRE(String(localeC) == "C");
    REQUIRE(std::locale().name() == "C");

    // Create default localizationManager
    LocalizationManager localizationManager;
    localeC = std::setlocale(LC_ALL, NULL);
    auto currentLocale = localizationManager.GetLocale();
    auto currentLocaleSid = localizationManager.GetLocaleSID();
    REQUIRE(std::locale().name() == "*");
    REQUIRE(String(localeC) == LocaleEnUTF8Keyword);

// Only "C" and "POSIX" locales are supported under MinGW port of GCC and libstdc++.
#if defined (KMP_COMPILER_MINGW)
    // Set empty locale
    REQUIRE_NOTHROW(ok = localizationManager.SetLocale(""));
    REQUIRE(ok);
    localeC = std::setlocale(LC_ALL, NULL);
    currentLocale = localizationManager.GetLocale();
    currentLocaleSid = localizationManager.GetLocaleSID();
    REQUIRE(std::locale().name() == "*");
    REQUIRE(String(localeC) == "C");
    REQUIRE(currentLocale == "C");
    REQUIRE(currentLocaleSid != SidLocaleInvalid);

    // Set 'C' locale
    REQUIRE_NOTHROW(ok = localizationManager.SetLocale("C"));
    REQUIRE(ok);
    localeC = std::setlocale(LC_ALL, NULL);
    currentLocale = localizationManager.GetLocale();
    currentLocaleSid = localizationManager.GetLocaleSID();
    REQUIRE(std::locale().name() == "*");
    REQUIRE(String(localeC) == "C");
    REQUIRE(currentLocale == "C");
    REQUIRE(currentLocaleSid != SidLocaleInvalid);

#else
    // Set 'en_US.UTF-8' locale
    REQUIRE_NOTHROW(ok = localizationManager.SetLocale(LocaleEnUTF8Keyword));
    REQUIRE_FALSE(ok); // already set locale
    localeC = std::setlocale(LC_ALL, NULL);
    currentLocale = localizationManager.GetLocale();
    currentLocaleSid = localizationManager.GetLocaleSID();
    REQUIRE(std::locale().name() == "*");
    REQUIRE(String(localeC) == LocaleEnUTF8Keyword);
    REQUIRE(currentLocale == LocaleEnUTF8Keyword);
    REQUIRE(currentLocaleSid == SidLocaleEnUTF8);

    // Set empty locale
    REQUIRE_NOTHROW(ok = localizationManager.SetLocale(""));
    REQUIRE(ok);
    localeC = std::setlocale(LC_ALL, NULL);
    currentLocale = localizationManager.GetLocale();
    currentLocaleSid = localizationManager.GetLocaleSID();
    REQUIRE(std::locale().name() == "*");
    REQUIRE(String(localeC) == "C");
    REQUIRE(currentLocale == "C");
    REQUIRE(currentLocaleSid != SidLocaleInvalid);

    // Set 'ru_RU.UTF-8' locale
    REQUIRE_NOTHROW(ok = localizationManager.SetLocale(LocaleRuUTF8Keyword));
    REQUIRE(ok);
    localeC = std::setlocale(LC_ALL, NULL);
    currentLocale = localizationManager.GetLocale();
    currentLocaleSid = localizationManager.GetLocaleSID();
    REQUIRE(std::locale().name() == "*");
    REQUIRE(String(localeC) == LocaleRuUTF8Keyword);
    REQUIRE(currentLocale == LocaleRuUTF8Keyword);
    REQUIRE(currentLocaleSid == SidLocaleRuUTF8);

    // Set 'C' locale
    REQUIRE_NOTHROW(ok = localizationManager.SetLocale("C"));
    REQUIRE(ok);
    localeC = std::setlocale(LC_ALL, NULL);
    currentLocale = localizationManager.GetLocale();
    currentLocaleSid = localizationManager.GetLocaleSID();
    REQUIRE(std::locale().name() == "*");
    REQUIRE(String(localeC) == "C");
    REQUIRE(currentLocale == "C");
    REQUIRE(currentLocaleSid != SidLocaleInvalid);

    // Set '.UTF-8' locale
    REQUIRE_NOTHROW(ok = localizationManager.SetLocale(".UTF8"));
    localeC = std::setlocale(LC_ALL, NULL);
    currentLocale = localizationManager.GetLocale();
    currentLocaleSid = localizationManager.GetLocaleSID();
    REQUIRE(std::locale().name() == "*");
    if (ok)
    {
        REQUIRE_FALSE(String(localeC) == "C"); // may be like 'Russian_Russia.utf8' and should not be C from previous call
        REQUIRE(currentLocale == ".UTF8");
        REQUIRE(currentLocaleSid != SidLocaleInvalid);
    }
    else // Linux might not accept ".UTF8"
    {
        REQUIRE(String(localeC) == "C");
        REQUIRE(currentLocale == "C");
        REQUIRE(currentLocaleSid != SidLocaleInvalid);
    }

    // Set 'de_DE' locale
    REQUIRE_NOTHROW(ok = localizationManager.SetLocale("de_DE"));
    localeC = std::setlocale(LC_ALL, NULL);
    currentLocale = localizationManager.GetLocale();
    currentLocaleSid = localizationManager.GetLocaleSID();
    REQUIRE(std::locale().name() == "*");
    bool deutschLocaleOk = ok;
    if (ok)
    {
        REQUIRE(String(localeC) == "de_DE");
        REQUIRE(currentLocale == "de_DE");
        REQUIRE(currentLocaleSid != SidLocaleInvalid);
    }
    else // Linux might not accept ".de_DE" (or other lang_LANG like)
    {
        REQUIRE(String(localeC) == "C");
        REQUIRE(currentLocale == "C");
        REQUIRE(currentLocaleSid != SidLocaleInvalid);
    }

    // Set invalid locale
    REQUIRE_NOTHROW(ok = localizationManager.SetLocale("definitely_invalid_locale_name"));
    localeC = std::setlocale(LC_ALL, NULL);
    currentLocale = localizationManager.GetLocale();
    currentLocaleSid = localizationManager.GetLocaleSID();
    REQUIRE(std::locale().name() == "*");
    REQUIRE_FALSE(ok);
    if (deutschLocaleOk)
    {
        REQUIRE(String(localeC) == "de_DE"); // should be same from previous successful call
        REQUIRE(currentLocale == "de_DE"); // should be same from previous successful call
        REQUIRE(currentLocaleSid != SidLocaleInvalid);
    }
    else
    {
        REQUIRE(String(localeC) == "C"); // should be same from previous unsuccessful call
        REQUIRE(currentLocale == "C"); // should be same from previous unsuccessful call
        REQUIRE(currentLocaleSid != SidLocaleInvalid);
    }

    // Set 'ru_RU.UTF-8' locale again
    REQUIRE_NOTHROW(ok = localizationManager.SetLocale(LocaleRuUTF8Keyword));
    REQUIRE(ok);
    localeC = std::setlocale(LC_ALL, NULL);
    currentLocale = localizationManager.GetLocale();
    currentLocaleSid = localizationManager.GetLocaleSID();
    REQUIRE(std::locale().name() == "*");
    REQUIRE(String(localeC) == LocaleRuUTF8Keyword);
    REQUIRE(currentLocale == LocaleRuUTF8Keyword);
    REQUIRE(currentLocaleSid == SidLocaleRuUTF8);
#endif
}
//--------------------------------------------------------------------------


TEST_CASE("Localization manager set/get locale", "[localization][locale]")
{
    LocalizationManager localizationManager;
    bool ok = false;

    LocaleStr localeStr = "";
    REQUIRE_NOTHROW(localeStr = localizationManager.GetLocale());
    auto currentLocaleSid = localizationManager.GetLocaleSID();
    REQUIRE(localeStr == LocaleEnUTF8Keyword);
    REQUIRE(currentLocaleSid == SidLocaleEnUTF8);

    // set en_US.UTF-8 again
    REQUIRE_NOTHROW(ok = localizationManager.SetLocale(LocaleEnUTF8Keyword));
    REQUIRE_FALSE(ok);
    currentLocaleSid = localizationManager.GetLocaleSID();
    REQUIRE(currentLocaleSid == SidLocaleEnUTF8);

    // set ru_RU.UTF-8
    REQUIRE_NOTHROW(ok = localizationManager.SetLocale(LocaleRuUTF8Keyword));
    REQUIRE(ok);
    REQUIRE_NOTHROW(localeStr = localizationManager.GetLocale());
    REQUIRE(localeStr == LocaleRuUTF8Keyword);
    currentLocaleSid = localizationManager.GetLocaleSID();
    REQUIRE(currentLocaleSid == SidLocaleRuUTF8);

    // set default locale
    REQUIRE_NOTHROW(ok = localizationManager.SetLocale(""));
    REQUIRE(ok);
    REQUIRE_NOTHROW(localeStr = localizationManager.GetLocale());
    REQUIRE(localeStr != LocaleRuUTF8Keyword);
    REQUIRE(not localeStr.empty());
    currentLocaleSid = localizationManager.GetLocaleSID();
    REQUIRE(currentLocaleSid != SidLocaleInvalid);

    // set invalid locale
    REQUIRE_NOTHROW(ok = localizationManager.SetLocale("jkrjtkjer"));
    REQUIRE_FALSE(ok);
    currentLocaleSid = localizationManager.GetLocaleSID();
    REQUIRE(currentLocaleSid != SidLocaleInvalid);
}
//--------------------------------------------------------------------------


TEST_CASE("Localization manager add/remove domain", "[localization][locale]")
{
    const auto defaultTranslationsPath = Filesystem::ToGenericU8String(Filesystem::GetCurrentFilepath().append(LocalesDirectory));

    LocalizationManager localizationManager;
    REQUIRE_NOTHROW(localizationManager.AddMessagesPath(defaultTranslationsPath));

    bool domainOperationTrue = true;
    REQUIRE_NOTHROW(domainOperationTrue = localizationManager.AddMessagesDomain(KMP_TR_DOMAIN_TESTS));
    REQUIRE(domainOperationTrue);

    // add already registered domain
    REQUIRE_NOTHROW(domainOperationTrue = localizationManager.AddMessagesDomain(KMP_TR_DOMAIN_TESTS));
    REQUIRE_FALSE(domainOperationTrue);

    // remove existing domain
    REQUIRE_NOTHROW(domainOperationTrue = localizationManager.RemoveMessagesDomain(KMP_TR_DOMAIN_TESTS));
    REQUIRE(domainOperationTrue);

    // add again
    REQUIRE_NOTHROW(domainOperationTrue = localizationManager.AddMessagesDomain(KMP_TR_DOMAIN_TESTS));
    REQUIRE(domainOperationTrue);

    // remove non-existing domain
    REQUIRE_NOTHROW(domainOperationTrue = localizationManager.RemoveMessagesDomain("UnknownDomain"));
    REQUIRE_FALSE(domainOperationTrue);
}
//--------------------------------------------------------------------------


TEST_CASE("Localization translator without context singular", "[localization][locale]")
{
    LocalizationManager localizationManager;
    // set ru_RU locale
    REQUIRE_NOTHROW(localizationManager.SetLocale(LocaleRuUTF8Keyword));

    TranslationStr yesStr;
    TranslationStr noStr;
    TranslationStr untranslatedStr;
    const auto yesStrArg = "Yes";
    const auto noStrArg = "No";

    // Without domain "Tests" and without "locale" path
    REQUIRE_NOTHROW(yesStr = Localization::Functions::Translate(KMP_TR_DOMAIN_TESTS, "Yes"));
    REQUIRE(yesStr == "Yes"); // without translation
    // non-literal argument
    REQUIRE_NOTHROW(yesStr = Localization::Functions::Translate(KMP_TR_DOMAIN_TESTS, yesStrArg));
    REQUIRE(yesStr == "Yes"); // without translation

    // add path
    const auto defaultTranslationsPath = Filesystem::ToGenericU8String(Filesystem::GetCurrentFilepath().append(LocalesDirectory));
    REQUIRE_NOTHROW(localizationManager.AddMessagesPath(defaultTranslationsPath));
    REQUIRE_NOTHROW(yesStr = Localization::Functions::Translate(KMP_TR_DOMAIN_TESTS, "Yes"));
    REQUIRE(yesStr == "Yes"); // without translation
    // non-literal argument
    REQUIRE_NOTHROW(yesStr = Localization::Functions::Translate(KMP_TR_DOMAIN_TESTS, yesStrArg));
    REQUIRE(yesStr == "Yes"); // without translation

    // add domain (translations must be ready)
    REQUIRE_NOTHROW(localizationManager.AddMessagesDomain(KMP_TR_DOMAIN_TESTS));
    REQUIRE_NOTHROW(yesStr = Localization::Functions::Translate(KMP_TR_DOMAIN_TESTS, "Yes"));
    REQUIRE(Utils::Utf8ToNarrow(yesStr) == "Да");
    REQUIRE_NOTHROW(noStr = Localization::Functions::Translate(KMP_TR_DOMAIN_TESTS, "No"));
    REQUIRE(Utils::Utf8ToNarrow(noStr) == "Нет");
    REQUIRE_NOTHROW(untranslatedStr = Localization::Functions::Translate(KMP_TR_DOMAIN_TESTS, "Untranslated"));
    REQUIRE(untranslatedStr == "Untranslated");
    // non-literal argument
    REQUIRE_NOTHROW(yesStr = Localization::Functions::Translate(KMP_TR_DOMAIN_TESTS, yesStrArg));
    REQUIRE(Utils::Utf8ToNarrow(yesStr) == "Да");
    REQUIRE_NOTHROW(noStr = Localization::Functions::Translate(KMP_TR_DOMAIN_TESTS, noStrArg));
    REQUIRE(Utils::Utf8ToNarrow(noStr) == "Нет");

    // switch to en_US
    REQUIRE(localizationManager.SetLocale(LocaleEnUTF8Keyword));
    REQUIRE_NOTHROW(yesStr = Localization::Functions::Translate(KMP_TR_DOMAIN_TESTS, "Yes"));
    REQUIRE(yesStr == "Yes");
    REQUIRE_NOTHROW(noStr = Localization::Functions::Translate(KMP_TR_DOMAIN_TESTS, "No"));
    REQUIRE(noStr == "No");
    REQUIRE_NOTHROW(untranslatedStr = Localization::Functions::Translate(KMP_TR_DOMAIN_TESTS, "Untranslated"));
    REQUIRE(untranslatedStr == "Untranslated");
    // non-literal argument
    REQUIRE_NOTHROW(yesStr = Localization::Functions::Translate(KMP_TR_DOMAIN_TESTS, yesStrArg));
    REQUIRE(yesStr == "Yes");
    REQUIRE_NOTHROW(noStr = Localization::Functions::Translate(KMP_TR_DOMAIN_TESTS, noStrArg));
    REQUIRE(noStr == "No");

    // switch to ru_RU again
    REQUIRE_NOTHROW(localizationManager.SetLocale(LocaleRuUTF8Keyword));
    REQUIRE_NOTHROW(yesStr = Localization::Functions::Translate(KMP_TR_DOMAIN_TESTS, "Yes"));
    REQUIRE(Utils::Utf8ToNarrow(yesStr) == "Да");
    REQUIRE_NOTHROW(noStr = Localization::Functions::Translate(KMP_TR_DOMAIN_TESTS, "No"));
    REQUIRE(Utils::Utf8ToNarrow(noStr) == "Нет");
    REQUIRE_NOTHROW(untranslatedStr = Localization::Functions::Translate(KMP_TR_DOMAIN_TESTS, "Untranslated"));
    REQUIRE(untranslatedStr == "Untranslated");
}
//--------------------------------------------------------------------------


TEST_CASE("Localization translator with context singular", "[localization][locale]")
{
    LocalizationManager localizationManager;
    REQUIRE_NOTHROW(localizationManager.SetLocale(LocaleRuUTF8Keyword));

    TranslationStr openVerbStr;
    TranslationStr openAdjStr;
    TranslationStr untranslatedStr;
    const TranslationStr openStrArg = "Open";
    const TranslationStr verbStrArg = "Verb";

    // Without domain "Tests" and without messages path
    REQUIRE_NOTHROW(openVerbStr = Localization::Functions::TranslateCtx(KMP_TR_DOMAIN_TESTS, "Open", "Verb"));
    REQUIRE(openVerbStr == "Open");
    // non-literal arguments
    REQUIRE_NOTHROW(openVerbStr = Localization::Functions::TranslateCtx(KMP_TR_DOMAIN_TESTS, openStrArg, "Verb"));
    REQUIRE(openVerbStr == "Open");
    REQUIRE_NOTHROW(openVerbStr = Localization::Functions::TranslateCtx(KMP_TR_DOMAIN_TESTS, "Open", verbStrArg));
    REQUIRE(openVerbStr == "Open");
    REQUIRE_NOTHROW(openVerbStr = Localization::Functions::TranslateCtx(KMP_TR_DOMAIN_TESTS, openStrArg, verbStrArg));
    REQUIRE(openVerbStr == "Open");

    // add path
    const auto defaultTranslationsPath = Filesystem::ToGenericU8String(Filesystem::GetCurrentFilepath().append(LocalesDirectory));
    REQUIRE_NOTHROW(localizationManager.AddMessagesPath(defaultTranslationsPath));
    REQUIRE_NOTHROW(openVerbStr = Localization::Functions::TranslateCtx(KMP_TR_DOMAIN_TESTS, "Open", "Verb"));
    REQUIRE(openVerbStr == "Open");

    // add domain "Tests"
    REQUIRE_NOTHROW(localizationManager.AddMessagesDomain(KMP_TR_DOMAIN_TESTS));
    REQUIRE_NOTHROW(openVerbStr = Localization::Functions::TranslateCtx(KMP_TR_DOMAIN_TESTS, "Open", "Verb"));
    REQUIRE(Utils::Utf8ToNarrow(openVerbStr) == "Открыть");
    REQUIRE_NOTHROW(openAdjStr = Localization::Functions::TranslateCtx(KMP_TR_DOMAIN_TESTS, "Open", "Adjective"));
    REQUIRE(Utils::Utf8ToNarrow(openAdjStr) == "Открытый");
    REQUIRE_NOTHROW(untranslatedStr = Localization::Functions::TranslateCtx(KMP_TR_DOMAIN_TESTS, "Untranslated", "Some context"));
    REQUIRE(untranslatedStr == "Untranslated");

    // switch to en_US
    REQUIRE(localizationManager.SetLocale(LocaleEnUTF8Keyword));
    REQUIRE_NOTHROW(openVerbStr = Localization::Functions::TranslateCtx(KMP_TR_DOMAIN_TESTS, "Open", "Verb"));
    REQUIRE(openVerbStr == "Open");
    REQUIRE_NOTHROW(openAdjStr = Localization::Functions::TranslateCtx(KMP_TR_DOMAIN_TESTS, "Open", "Adjective"));
    REQUIRE(openAdjStr == "Open");
    REQUIRE_NOTHROW(untranslatedStr = Localization::Functions::TranslateCtx(KMP_TR_DOMAIN_TESTS, "Untranslated", "Some context"));
    REQUIRE(untranslatedStr == "Untranslated");

    // switch to ru_RU again
    REQUIRE(localizationManager.SetLocale(LocaleRuUTF8Keyword));
    REQUIRE_NOTHROW(openVerbStr = Localization::Functions::TranslateCtx(KMP_TR_DOMAIN_TESTS, "Open", "Verb"));
    REQUIRE(Utils::Utf8ToNarrow(openVerbStr) == "Открыть");
    REQUIRE_NOTHROW(openAdjStr = Localization::Functions::TranslateCtx(KMP_TR_DOMAIN_TESTS, "Open", "Adjective"));
    REQUIRE(Utils::Utf8ToNarrow(openAdjStr) == "Открытый");
    REQUIRE_NOTHROW(untranslatedStr = Localization::Functions::TranslateCtx(KMP_TR_DOMAIN_TESTS, "Untranslated", "Some context"));
    REQUIRE(untranslatedStr == "Untranslated");
}
//--------------------------------------------------------------------------


TEST_CASE("Localization manager Translation functions without context singular", "[localization][locale]")
{
    LocalizationManager localizationManager;
    REQUIRE_NOTHROW(localizationManager.SetLocale(LocaleRuUTF8Keyword));
    const auto defaultTranslationsPath = Filesystem::ToGenericU8String(Filesystem::GetCurrentFilepath().append(LocalesDirectory));
    REQUIRE_NOTHROW(localizationManager.AddMessagesPath(defaultTranslationsPath));
    bool ok = false;
    REQUIRE_NOTHROW(ok = localizationManager.AddMessagesDomain(KMP_TR_DOMAIN_TESTS));
    REQUIRE(ok);

    REQUIRE_NOTHROW(localizationManager.Translate(KMP_TR_DOMAIN_TESTS, "Yes"));
    REQUIRE_NOTHROW(localizationManager.Translate(KMP_TR_DOMAIN_TESTS, "No"));
    REQUIRE_NOTHROW(localizationManager.Translate(KMP_TR_DOMAIN_TESTS, "Untranslated"));

    TranslationStr yesStr;
    TranslationStr noStr;
    TranslationStr untranslatedStr;
    TranslationStr unknownStr;
    const TranslationStr fallback = "fallback";

    // existing domain Translation
    REQUIRE_NOTHROW(yesStr = localizationManager.Translation(SidTrDomainTests, "Yes"_sid));
    REQUIRE(Utils::Utf8ToNarrow(yesStr) == "Да");
    REQUIRE_NOTHROW(noStr = localizationManager.Translation(SidTrDomainTests, "No"_sid));
    REQUIRE(Utils::Utf8ToNarrow(noStr) == "Нет");
    REQUIRE_NOTHROW(untranslatedStr = localizationManager.Translation(SidTrDomainTests, "Untranslated"_sid));
    REQUIRE(untranslatedStr == "Untranslated");
    REQUIRE_NOTHROW(unknownStr = localizationManager.Translation(SidTrDomainTests, "Unknown"_sid));
    REQUIRE(unknownStr.empty());

    // existing domain TranslationOrFallback
    REQUIRE_NOTHROW(yesStr = localizationManager.TranslationOrFallback(SidTrDomainTests, "Yes"_sid, "FALLBACK"));
    REQUIRE(Utils::Utf8ToNarrow(yesStr) == "Да");
    REQUIRE_NOTHROW(untranslatedStr = localizationManager.TranslationOrFallback(SidTrDomainTests, "Untranslated"_sid, "FALLBACK"));
    REQUIRE(untranslatedStr == "Untranslated");
    REQUIRE_NOTHROW(unknownStr = localizationManager.TranslationOrFallback(SidTrDomainTests, "Unknown"_sid, "FALLBACK"));
    REQUIRE(unknownStr == "FALLBACK");
    // non-literal argument
    REQUIRE_NOTHROW(unknownStr = localizationManager.TranslationOrFallback(SidTrDomainTests, "Unknown"_sid, fallback));
    REQUIRE(unknownStr == "fallback");

    // non-existing domain Translation
    REQUIRE_NOTHROW(yesStr = localizationManager.Translation(123, "Yes"_sid));
    REQUIRE(yesStr.empty());
    REQUIRE_NOTHROW(noStr = localizationManager.Translation(123, "No"_sid));
    REQUIRE(noStr.empty());
    REQUIRE_NOTHROW(untranslatedStr = localizationManager.Translation(123, "Untranslated"_sid));
    REQUIRE(untranslatedStr.empty());

    // non-existing domain TranslationOrFallback
    REQUIRE_NOTHROW(yesStr = localizationManager.TranslationOrFallback(123, "Yes"_sid, "FALLBACK"));
    REQUIRE(yesStr == "FALLBACK");

    // check again after remove "Tests" domain
    REQUIRE_NOTHROW(localizationManager.RemoveMessagesDomain(KMP_TR_DOMAIN_TESTS));
    REQUIRE_NOTHROW(yesStr = localizationManager.Translation(SidTrDomainTests, "Yes"_sid));
    REQUIRE(yesStr.empty());
    REQUIRE_NOTHROW(noStr = localizationManager.Translation(SidTrDomainTests, "No"_sid));
    REQUIRE(noStr.empty());
    REQUIRE_NOTHROW(untranslatedStr = localizationManager.Translation(SidTrDomainTests, "Untranslated"_sid));
    REQUIRE(untranslatedStr.empty());

    // check again TranslationOrFallback
    REQUIRE_NOTHROW(yesStr = localizationManager.TranslationOrFallback(SidTrDomainTests, "Yes"_sid, "FALLBACK"));
    REQUIRE(yesStr == "FALLBACK");
    REQUIRE_NOTHROW(untranslatedStr = localizationManager.TranslationOrFallback(SidTrDomainTests, "Untranslated"_sid, "FALLBACK"));
    REQUIRE(untranslatedStr == "FALLBACK");
    REQUIRE_NOTHROW(unknownStr = localizationManager.TranslationOrFallback(SidTrDomainTests, "Unknown"_sid, "FALLBACK"));
    REQUIRE(unknownStr == "FALLBACK");
    // non-literal argument
    REQUIRE_NOTHROW(unknownStr = localizationManager.TranslationOrFallback(SidTrDomainTests, "Unknown"_sid, fallback));
    REQUIRE(unknownStr == "fallback");
}
//--------------------------------------------------------------------------


TEST_CASE("Localization manager Translation functions with context singular", "[localization][locale]")
{
    TranslationStr openVerbStr;
    TranslationStr openAdjStr;
    TranslationStr untranslatedStr;
    TranslationStr unknownStr;
    const TranslationStr fallback = "fallback";

    LocalizationManager localizationManager;
    REQUIRE_NOTHROW(localizationManager.SetLocale(LocaleRuUTF8Keyword));
    const auto defaultTranslationsPath = Filesystem::ToGenericU8String(Filesystem::GetCurrentFilepath().append(LocalesDirectory));
    REQUIRE_NOTHROW(localizationManager.AddMessagesPath(defaultTranslationsPath));
    bool ok = false;
    REQUIRE_NOTHROW(ok = localizationManager.AddMessagesDomain(KMP_TR_DOMAIN_TESTS));
    REQUIRE(ok);

    // add existing translations with existing context
    REQUIRE_NOTHROW(localizationManager.TranslateCtx(KMP_TR_DOMAIN_TESTS, "Open", "Verb", "OpenVerb"_sid));
    REQUIRE_NOTHROW(localizationManager.TranslateCtx(KMP_TR_DOMAIN_TESTS, "Open", "Adjective", "OpenAdjective"_sid));
    REQUIRE_NOTHROW(localizationManager.TranslateCtx(KMP_TR_DOMAIN_TESTS, "Untranslated", "Some context", "UntranslatedSomeContext"_sid));

    // check existing translations with existing context
    REQUIRE_NOTHROW(openVerbStr = localizationManager.TranslationCtx(SidTrDomainTests, "OpenVerb"_sid));
    REQUIRE(Utils::Utf8ToNarrow(openVerbStr) == "Открыть");
    REQUIRE_NOTHROW(openAdjStr = localizationManager.TranslationCtx(SidTrDomainTests, "OpenAdjective"_sid));
    REQUIRE(Utils::Utf8ToNarrow(openAdjStr) == "Открытый");
    REQUIRE_NOTHROW(untranslatedStr = localizationManager.TranslationCtx(SidTrDomainTests, "UntranslatedSomeContext"_sid));
    REQUIRE(untranslatedStr == "Untranslated");
    REQUIRE_NOTHROW(unknownStr = localizationManager.TranslationCtx(SidTrDomainTests, "Unknown_SomeContext"_sid));
    REQUIRE(unknownStr.empty());

    // check for invalid domain
    REQUIRE_NOTHROW(openVerbStr = localizationManager.TranslationCtx(123, "OpenVerb"_sid));
    REQUIRE(openVerbStr.empty());
    REQUIRE_NOTHROW(openAdjStr = localizationManager.TranslationCtx(123, "OpenAdjective"_sid));
    REQUIRE(openAdjStr.empty());
    REQUIRE_NOTHROW(untranslatedStr = localizationManager.TranslationCtx(123, "UntranslatedSomeContext"_sid));
    REQUIRE(untranslatedStr.empty());
    REQUIRE_NOTHROW(unknownStr = localizationManager.TranslationCtx(123, "Unknown_SomeContext"_sid));
    REQUIRE(unknownStr.empty());

    // check with unknown identifiers
    REQUIRE_NOTHROW(openVerbStr = localizationManager.TranslationCtx(SidTrDomainTests, "OpenFAILURE"_sid));
    REQUIRE(openVerbStr.empty());
    REQUIRE_NOTHROW(openAdjStr = localizationManager.TranslationCtx(SidTrDomainTests, "OpenFAILURE"_sid));
    REQUIRE(openAdjStr.empty());
    REQUIRE_NOTHROW(untranslatedStr = localizationManager.TranslationCtx(SidTrDomainTests, "UntranslatedFAILURE"_sid));
    REQUIRE(untranslatedStr.empty());
    REQUIRE_NOTHROW(unknownStr = localizationManager.TranslationCtx(SidTrDomainTests, "UnknownFAILURE"_sid));
    REQUIRE(unknownStr.empty());

    // check TranslationCtxOrFallback with valid identifiers
    REQUIRE_NOTHROW(openVerbStr = localizationManager.TranslationCtxOrFallback(SidTrDomainTests, "OpenVerb"_sid, "FALLBACK"));
    REQUIRE(Utils::Utf8ToNarrow(openVerbStr) == "Открыть");
    REQUIRE_NOTHROW(openAdjStr = localizationManager.TranslationCtxOrFallback(SidTrDomainTests, "OpenAdjective"_sid, "FALLBACK"));
    REQUIRE(Utils::Utf8ToNarrow(openAdjStr) == "Открытый");
    REQUIRE_NOTHROW(untranslatedStr = localizationManager.TranslationCtxOrFallback(SidTrDomainTests, "UntranslatedSomeContext"_sid, "FALLBACK"));
    REQUIRE(untranslatedStr == "Untranslated");
    // non-literal argument
    REQUIRE_NOTHROW(untranslatedStr = localizationManager.TranslationCtxOrFallback(SidTrDomainTests, "UntranslatedSomeContext"_sid, fallback));
    REQUIRE(untranslatedStr == "Untranslated");


    // check TranslationCtxOrFallback with invalid identifiers
    REQUIRE_NOTHROW(openVerbStr = localizationManager.TranslationCtxOrFallback(SidTrDomainTests, "Open_FAILURE"_sid, "FALLBACK"));
    REQUIRE(openVerbStr == "FALLBACK");
    REQUIRE_NOTHROW(openAdjStr = localizationManager.TranslationCtxOrFallback(SidTrDomainTests, "OPEN_Adjective"_sid, "FALLBACK"));
    REQUIRE(openAdjStr == "FALLBACK");
    // non-literal argument
    REQUIRE_NOTHROW(unknownStr = localizationManager.TranslationCtxOrFallback(SidTrDomainTests, "OPEN_Adjective"_sid, fallback));
    REQUIRE(unknownStr == "fallback");

    // check TranslationCtxOrFallback with invalid domain
    REQUIRE_NOTHROW(openVerbStr = localizationManager.TranslationCtxOrFallback(123, "OpenVerb"_sid, "FALLBACK"));
    REQUIRE(openVerbStr == "FALLBACK");
    REQUIRE_NOTHROW(untranslatedStr = localizationManager.TranslationCtxOrFallback(123, "UntranslatedSomeContext"_sid, "FALLBACK"));
    REQUIRE(untranslatedStr == "FALLBACK");
    // non-literal argument
    REQUIRE_NOTHROW(untranslatedStr = localizationManager.TranslationCtxOrFallback(123, "UntranslatedSomeContext"_sid, fallback));
    REQUIRE(untranslatedStr == "fallback");

    // check TranslationCtx with valid identifiers but without domain
    REQUIRE_NOTHROW(localizationManager.RemoveMessagesDomain(KMP_TR_DOMAIN_TESTS));
    REQUIRE_NOTHROW(openVerbStr = localizationManager.TranslationCtx(SidTrDomainTests, "OpenVerb"_sid));
    REQUIRE(openVerbStr.empty());
    REQUIRE_NOTHROW(openAdjStr = localizationManager.TranslationCtx(SidTrDomainTests, "OpenAdjective"_sid));
    REQUIRE(openAdjStr.empty());
    REQUIRE_NOTHROW(untranslatedStr = localizationManager.TranslationCtx(SidTrDomainTests, "UntranslatedSomeContext"_sid));
    REQUIRE(untranslatedStr.empty());
    REQUIRE_NOTHROW(unknownStr = localizationManager.TranslationCtx(SidTrDomainTests, "Unknown_Some context"_sid));
    REQUIRE(unknownStr.empty());

    // check TranslationCtxOrFallback with valid identifiers but without domain
    REQUIRE_NOTHROW(localizationManager.RemoveMessagesDomain(KMP_TR_DOMAIN_TESTS));
    REQUIRE_NOTHROW(openVerbStr = localizationManager.TranslationCtxOrFallback(SidTrDomainTests, "OpenVerb"_sid, "FALLBACK"));
    REQUIRE(openVerbStr == "FALLBACK");
    REQUIRE_NOTHROW(openAdjStr = localizationManager.TranslationCtxOrFallback(SidTrDomainTests, "OpenAdjective"_sid, "FALLBACK"));
    REQUIRE(openAdjStr == "FALLBACK");
    REQUIRE_NOTHROW(untranslatedStr = localizationManager.TranslationCtxOrFallback(SidTrDomainTests, "UntranslatedSomeContext"_sid, "FALLBACK"));
    REQUIRE(untranslatedStr == "FALLBACK");
    // non-literal argument
    REQUIRE_NOTHROW(untranslatedStr = localizationManager.TranslationCtxOrFallback(SidTrDomainTests, "UntranslatedSomeContext"_sid, fallback));
    REQUIRE(untranslatedStr == "fallback");
}
//--------------------------------------------------------------------------


TEST_CASE("Localization manager dictionaries without context singular", "[localization][locale]")
{
    TranslationStr yesStr;
    TranslationStr noStr;
    TranslationStr untranslatedStr;
    TranslationStr unknownStr;

    LocalizationManager localizationManager;
    bool ok = false;
    REQUIRE_NOTHROW(ok = localizationManager.SetLocale(LocaleRuUTF8Keyword));
    REQUIRE(ok);
    REQUIRE_NOTHROW(ok = localizationManager.AddMessagesDomain(KMP_TR_DOMAIN_TESTS));
    REQUIRE(ok);

    // try add "tests" domain again
    REQUIRE_NOTHROW(ok = localizationManager.AddMessagesDomain(KMP_TR_DOMAIN_TESTS));
    REQUIRE_FALSE(ok);

    // check double remove
    REQUIRE_NOTHROW(ok = localizationManager.RemoveMessagesDomain(KMP_TR_DOMAIN_TESTS));
    REQUIRE(ok);
    REQUIRE_NOTHROW(ok = localizationManager.RemoveMessagesDomain(KMP_TR_DOMAIN_TESTS));
    REQUIRE_FALSE(ok);

    // add again
    REQUIRE_NOTHROW(ok = localizationManager.AddMessagesDomain(KMP_TR_DOMAIN_TESTS));
    REQUIRE(ok);

    // try add without messages path set
    REQUIRE_NOTHROW(localizationManager.Translate(KMP_TR_DOMAIN_TESTS, "Yes"));
    REQUIRE_NOTHROW(localizationManager.Translate(KMP_TR_DOMAIN_TESTS, "No"));
    REQUIRE_NOTHROW(yesStr = localizationManager.Translation(SidTrDomainTests, "Yes"_sid));
    REQUIRE_NOTHROW(noStr = localizationManager.Translation(SidTrDomainTests, "No"_sid));
    REQUIRE(yesStr == "Yes");
    REQUIRE(noStr == "No");

    // try add again after messages path set
    const auto defaultTranslationsPath = Filesystem::ToGenericU8String(Filesystem::GetCurrentFilepath().append(LocalesDirectory));
    REQUIRE_NOTHROW(localizationManager.AddMessagesPath(defaultTranslationsPath));
    REQUIRE_NOTHROW(ok = localizationManager.RemoveMessagesDomain(KMP_TR_DOMAIN_TESTS));
    REQUIRE(ok);
    REQUIRE_NOTHROW(ok = localizationManager.AddMessagesDomain(KMP_TR_DOMAIN_TESTS));
    REQUIRE(ok);
    REQUIRE_NOTHROW(localizationManager.Translate(KMP_TR_DOMAIN_TESTS, "Yes"));
    REQUIRE_NOTHROW(localizationManager.Translate(KMP_TR_DOMAIN_TESTS, "No"));
    REQUIRE_NOTHROW(localizationManager.Translate(KMP_TR_DOMAIN_TESTS, "Untranslated"));
    REQUIRE_NOTHROW(yesStr = localizationManager.Translation(SidTrDomainTests, "Yes"_sid));
    REQUIRE_NOTHROW(noStr = localizationManager.Translation(SidTrDomainTests, "No"_sid));
    REQUIRE_NOTHROW(untranslatedStr = localizationManager.Translation(SidTrDomainTests, "Untranslated"_sid));
    REQUIRE_NOTHROW(unknownStr = localizationManager.Translation(SidTrDomainTests, "Unknown"_sid));
    REQUIRE(Utils::Utf8ToNarrow(yesStr) == "Да");
    REQUIRE(Utils::Utf8ToNarrow(noStr) == "Нет");
    REQUIRE(untranslatedStr == "Untranslated");
    REQUIRE(unknownStr.empty());

    // try after remove "Tests" domain
    REQUIRE_NOTHROW(ok = localizationManager.RemoveMessagesDomain(KMP_TR_DOMAIN_TESTS));
    REQUIRE(ok);
    REQUIRE_NOTHROW(yesStr = localizationManager.Translation(SidTrDomainTests, "Yes"_sid));
    REQUIRE_NOTHROW(noStr = localizationManager.Translation(SidTrDomainTests, "No"_sid));
    REQUIRE(yesStr.empty());
    REQUIRE(noStr.empty());
}
//--------------------------------------------------------------------------


TEST_CASE("Localization manager dictionaries with context singular", "[localization][locale]")
{
    LocalizationManager localizationManager;
    REQUIRE_NOTHROW(localizationManager.SetLocale(LocaleRuUTF8Keyword));
    const auto defaultTranslationsPath = Filesystem::ToGenericU8String(Filesystem::GetCurrentFilepath().append(LocalesDirectory));
    REQUIRE_NOTHROW(localizationManager.AddMessagesPath(defaultTranslationsPath));
    bool ok = false;
    REQUIRE_NOTHROW(ok = localizationManager.AddMessagesDomain(KMP_TR_DOMAIN_TESTS));
    REQUIRE(ok);

    TranslationStr openVerbStr;
    TranslationStr openAdjStr;
    TranslationStr untranslatedStr;
    TranslationStr unknownStr;
    const TranslationStr fallback = "fallback";

    REQUIRE_NOTHROW(localizationManager.TranslateCtx(KMP_TR_DOMAIN_TESTS, "Open", "Verb", "OpenVerb"_sid));
    REQUIRE_NOTHROW(localizationManager.TranslateCtx(KMP_TR_DOMAIN_TESTS, "Open", "Adjective", "OpenAdjective"_sid));
    REQUIRE_NOTHROW(localizationManager.TranslateCtx(KMP_TR_DOMAIN_TESTS, "Untranslated", "Some context", "UntranslatedSome context"_sid));

    // try TranslationCtx invalid identifier
    REQUIRE_NOTHROW(openVerbStr = localizationManager.TranslationCtx(SidTrDomainTests, "OpenVERB"_sid));
    REQUIRE(openVerbStr.empty());

    // try TranslationCtx valid identifier but invalid domain
    REQUIRE_NOTHROW(localizationManager.TranslateCtx("123", "Open", "Verb", "OpenVerb"_sid));
    REQUIRE_NOTHROW(openVerbStr = localizationManager.TranslationCtx(123, "OpenVerb"_sid));
    REQUIRE(openVerbStr.empty());

    // try TranslationCtx valid identifier
    REQUIRE_NOTHROW(openVerbStr = localizationManager.TranslationCtx(SidTrDomainTests, "OpenVerb"_sid));
    REQUIRE_NOTHROW(openAdjStr = localizationManager.TranslationCtx(SidTrDomainTests, "OpenAdjective"_sid));
    REQUIRE_NOTHROW(untranslatedStr = localizationManager.TranslationCtx(SidTrDomainTests, "UntranslatedSome context"_sid));
    REQUIRE(Utils::Utf8ToNarrow(openVerbStr) == "Открыть");
    REQUIRE(Utils::Utf8ToNarrow(openAdjStr) == "Открытый");
    REQUIRE(untranslatedStr == "Untranslated");

    // try TranslationCtx after remove "Tests" domain
    REQUIRE_NOTHROW(ok = localizationManager.RemoveMessagesDomain(KMP_TR_DOMAIN_TESTS));
    REQUIRE(ok);
    REQUIRE_NOTHROW(openVerbStr = localizationManager.TranslationCtx(SidTrDomainTests, "OpenVerb"_sid));
    REQUIRE_NOTHROW(openAdjStr = localizationManager.TranslationCtx(SidTrDomainTests, "OpenAdjective"_sid));
    REQUIRE_NOTHROW(untranslatedStr = localizationManager.TranslationCtx(SidTrDomainTests, "UntranslatedSome context"_sid));
    REQUIRE(openVerbStr.empty());
    REQUIRE(openAdjStr.empty());
    REQUIRE(untranslatedStr.empty());

    REQUIRE_NOTHROW(ok = localizationManager.AddMessagesDomain(KMP_TR_DOMAIN_TESTS));
    REQUIRE(ok);
    REQUIRE_NOTHROW(localizationManager.TranslateCtx(KMP_TR_DOMAIN_TESTS, "Open", "Verb", "OpenVerb"_sid));
    REQUIRE_NOTHROW(localizationManager.TranslateCtx(KMP_TR_DOMAIN_TESTS, "Open", "Adjective", "OpenAdjective"_sid));
    REQUIRE_NOTHROW(localizationManager.TranslateCtx(KMP_TR_DOMAIN_TESTS, "Untranslated", "Some context", "UntranslatedSome context"_sid));

    // try TranslationCtxOrFallback valid domain invalid identifier
    REQUIRE_NOTHROW(openVerbStr = localizationManager.TranslationCtxOrFallback(SidTrDomainTests, "OPENVerb"_sid, "FALLBACK"));
    REQUIRE(openVerbStr == "FALLBACK");
    // non-literal argument
    REQUIRE_NOTHROW(openVerbStr = localizationManager.TranslationCtxOrFallback(SidTrDomainTests, "OPENVerb"_sid, fallback));
    REQUIRE(openVerbStr == "fallback");

    // try TranslationCtxOrFallback invalid domain valid identifier
    REQUIRE_NOTHROW(openVerbStr = localizationManager.TranslationCtxOrFallback(123, "OpenVerb"_sid, "FALLBACK"));
    REQUIRE(openVerbStr == "FALLBACK");
    // non-literal argument
    REQUIRE_NOTHROW(openVerbStr = localizationManager.TranslationCtxOrFallback(123, "OpenVerb"_sid, fallback));
    REQUIRE(openVerbStr == "fallback");

    // try TranslationCtxOrFallback all valid
    REQUIRE_NOTHROW(openVerbStr = localizationManager.TranslationCtxOrFallback(SidTrDomainTests, "OpenVerb"_sid, "FALLBACK"));
    REQUIRE_FALSE(openVerbStr == "FALLBACK");
    // non-literal argument
    REQUIRE_NOTHROW(openVerbStr = localizationManager.TranslationCtxOrFallback(SidTrDomainTests, "OpenVerb"_sid, fallback));
    REQUIRE_FALSE(openVerbStr == "fallback");

    // try TranslationCtxOrFallback after remove "Tests" domain
    REQUIRE_NOTHROW(ok = localizationManager.RemoveMessagesDomain(KMP_TR_DOMAIN_TESTS));
    REQUIRE(ok);
    REQUIRE_NOTHROW(openVerbStr = localizationManager.TranslationCtxOrFallback(SidTrDomainTests, "OpenVerb"_sid, "FALLBACK"));
    REQUIRE(openVerbStr == "FALLBACK");
    // non-literal argument
    REQUIRE_NOTHROW(openVerbStr = localizationManager.TranslationCtxOrFallback(SidTrDomainTests, "OpenVerb"_sid, fallback));
    REQUIRE(openVerbStr == "fallback");
}
//--------------------------------------------------------------------------


TEST_CASE("Localization translator without context plural", "[localization][locale]")
{
    LocalizationManager localizationManager;
    REQUIRE_NOTHROW(localizationManager.SetLocale(LocaleRuUTF8Keyword));
    const auto defaultTranslationsPath = Filesystem::ToGenericU8String(Filesystem::GetCurrentFilepath().append(LocalesDirectory));
    REQUIRE_NOTHROW(localizationManager.AddMessagesPath(defaultTranslationsPath));
    bool ok = false;
    REQUIRE_NOTHROW(ok = localizationManager.AddMessagesDomain(KMP_TR_DOMAIN_TESTS));
    REQUIRE(ok);

    TranslationStr appleStrUnformattedForm1;
    TranslationStr appleStrUnformattedForm2;
    TranslationStr appleStrUnformattedForm3;
    TranslationStr appleStr0;
    TranslationStr appleStr1;
    TranslationStr appleStr2;
    TranslationStr appleStr5;
    TranslationStr appleStr11;
    TranslationStr appleStr21;

    REQUIRE_NOTHROW(appleStrUnformattedForm1 = Localization::Functions::Translate(KMP_TR_DOMAIN_TESTS, "{1} apple", "{1} apples", 1));
    REQUIRE_NOTHROW(appleStrUnformattedForm2 = Localization::Functions::Translate(KMP_TR_DOMAIN_TESTS, "{1} apple", "{1} apples", 2));
    REQUIRE_NOTHROW(appleStrUnformattedForm3 = Localization::Functions::Translate(KMP_TR_DOMAIN_TESTS, "{1} apple", "{1} apples", 5));
    REQUIRE_FALSE(appleStrUnformattedForm1.empty());
    REQUIRE_FALSE(appleStrUnformattedForm2.empty());
    REQUIRE_FALSE(appleStrUnformattedForm3.empty());

    // existing domain Translation Russian
    REQUIRE_NOTHROW(appleStr1 = Localization::Functions::Format(appleStrUnformattedForm1, 1));
    REQUIRE(Utils::Utf8ToNarrow(appleStr1) == "1 яблоко");
    REQUIRE_NOTHROW(appleStr2 = Localization::Functions::Format(appleStrUnformattedForm2, 2));
    REQUIRE(Utils::Utf8ToNarrow(appleStr2) == "2 яблока");
    REQUIRE_NOTHROW(appleStr5 = Localization::Functions::Format(appleStrUnformattedForm3, 5));
    REQUIRE(Utils::Utf8ToNarrow(appleStr5) == "5 яблок");
    REQUIRE_NOTHROW(appleStr11 = Localization::Functions::Format(appleStrUnformattedForm3, 11));
    REQUIRE(Utils::Utf8ToNarrow(appleStr11) == "11 яблок");
    REQUIRE_NOTHROW(appleStr0 = Localization::Functions::Format(appleStrUnformattedForm3, 0));
    REQUIRE(Utils::Utf8ToNarrow(appleStr0) == "0 яблок");
    REQUIRE_NOTHROW(appleStr21 = Localization::Functions::Format(appleStrUnformattedForm1, 21));
    REQUIRE(Utils::Utf8ToNarrow(appleStr21) == "21 яблоко");

    // existing domain Translation English
    REQUIRE_NOTHROW(localizationManager.SetLocale(LocaleEnUTF8Keyword));
    REQUIRE_NOTHROW(appleStrUnformattedForm1 = Localization::Functions::Translate(KMP_TR_DOMAIN_TESTS, "{1} apple", "{1} apples", 1));
    REQUIRE_NOTHROW(appleStrUnformattedForm2 = Localization::Functions::Translate(KMP_TR_DOMAIN_TESTS, "{1} apple", "{1} apples", 2));
    REQUIRE_NOTHROW(appleStrUnformattedForm3 = Localization::Functions::Translate(KMP_TR_DOMAIN_TESTS, "{1} apple", "{1} apples", 5));
    REQUIRE_FALSE(appleStrUnformattedForm1.empty());
    REQUIRE_FALSE(appleStrUnformattedForm2.empty());
    REQUIRE_FALSE(appleStrUnformattedForm3.empty());
    REQUIRE_NOTHROW(appleStr1 = Localization::Functions::Format(appleStrUnformattedForm1, 1));
    REQUIRE(appleStr1 == "1 apple");
    REQUIRE_NOTHROW(appleStr2 = Localization::Functions::Format(appleStrUnformattedForm2, 2));
    REQUIRE(appleStr2 == "2 apples");
    REQUIRE_NOTHROW(appleStr5 = Localization::Functions::Format(appleStrUnformattedForm3, 5));
    REQUIRE(appleStr5 == "5 apples");
    REQUIRE_NOTHROW(appleStr11 = Localization::Functions::Format(appleStrUnformattedForm3, 11));
    REQUIRE(appleStr11 == "11 apples");
    REQUIRE_NOTHROW(appleStr0 = Localization::Functions::Format(appleStrUnformattedForm3, 0));
    REQUIRE(appleStr0 == "0 apples");
    REQUIRE_NOTHROW(appleStr21 = Localization::Functions::Format(appleStrUnformattedForm2, 21));
    REQUIRE(appleStr21 == "21 apples");
}
//--------------------------------------------------------------------------


TEST_CASE("Localization manager dictionaries without context plural", "[localization][locale]")
{
    LocalizationManager localizationManager;
    REQUIRE_NOTHROW(localizationManager.SetLocale(LocaleRuUTF8Keyword));
    const auto defaultTranslationsPath = Filesystem::ToGenericU8String(Filesystem::GetCurrentFilepath().append(LocalesDirectory));
    REQUIRE_NOTHROW(localizationManager.AddMessagesPath(defaultTranslationsPath));
    bool ok = false;
    REQUIRE_NOTHROW(ok = localizationManager.AddMessagesDomain(KMP_TR_DOMAIN_TESTS));
    REQUIRE(ok);

    TranslationStr appleStrUnformatted;
    TranslationStr appleStr0;
    TranslationStr appleStr1;
    TranslationStr appleStr2;
    TranslationStr appleStr5;
    TranslationStr appleStr11;
    TranslationStr appleStr21;

    REQUIRE_NOTHROW(localizationManager.Translate(KMP_TR_DOMAIN_TESTS, "{1} apple", "{1} apples", 1, "apples"_sid));

    REQUIRE_NOTHROW(appleStr0 = localizationManager.TranslationPluralFormatted(SidTrDomainTests, "apples"_sid, 0));
    REQUIRE(Utils::Utf8ToNarrow(appleStr0) == "0 яблок");
    REQUIRE_NOTHROW(appleStrUnformatted = localizationManager.TranslationPlural(SidTrDomainTests, "apples"_sid, 0));
    REQUIRE_NOTHROW(appleStr0 = Localization::Functions::Format(appleStrUnformatted, 0));
    REQUIRE(Utils::Utf8ToNarrow(appleStr0) == "0 яблок");

    REQUIRE_NOTHROW(appleStr5 = localizationManager.TranslationPluralFormatted(SidTrDomainTests, "apples"_sid, 5));
    REQUIRE(Utils::Utf8ToNarrow(appleStr5) == "5 яблок");
    REQUIRE_NOTHROW(appleStrUnformatted = localizationManager.TranslationPlural(SidTrDomainTests, "apples"_sid, 5));
    REQUIRE_NOTHROW(appleStr5 = Localization::Functions::Format(appleStrUnformatted, 5));
    REQUIRE(Utils::Utf8ToNarrow(appleStr5) == "5 яблок");

    REQUIRE_NOTHROW(appleStr11 = localizationManager.TranslationPluralFormatted(SidTrDomainTests, "apples"_sid, 11));
    REQUIRE(Utils::Utf8ToNarrow(appleStr11) == "11 яблок");
    REQUIRE_NOTHROW(appleStrUnformatted = localizationManager.TranslationPlural(SidTrDomainTests, "apples"_sid, 11));
    REQUIRE_NOTHROW(appleStr11 = Localization::Functions::Format(appleStrUnformatted, 11));
    REQUIRE(Utils::Utf8ToNarrow(appleStr11) == "11 яблок");

    REQUIRE_NOTHROW(appleStr1 = localizationManager.TranslationPluralFormatted(SidTrDomainTests, "apples"_sid, 1));
    REQUIRE(Utils::Utf8ToNarrow(appleStr1) == "1 яблоко");
    REQUIRE_NOTHROW(appleStrUnformatted = localizationManager.TranslationPlural(SidTrDomainTests, "apples"_sid, 1));
    REQUIRE_NOTHROW(appleStr1 = Localization::Functions::Format(appleStrUnformatted, 1));
    REQUIRE(Utils::Utf8ToNarrow(appleStr1) == "1 яблоко");

    REQUIRE_NOTHROW(appleStr21 = localizationManager.TranslationPluralFormatted(SidTrDomainTests, "apples"_sid, 21));
    REQUIRE(Utils::Utf8ToNarrow(appleStr21) == "21 яблоко");
    REQUIRE_NOTHROW(appleStrUnformatted = localizationManager.TranslationPlural(SidTrDomainTests, "apples"_sid, 21));
    REQUIRE_NOTHROW(appleStr21 = Localization::Functions::Format(appleStrUnformatted, 21));
    REQUIRE(Utils::Utf8ToNarrow(appleStr21) == "21 яблоко");

    REQUIRE_NOTHROW(appleStr2 = localizationManager.TranslationPluralFormatted(SidTrDomainTests, "apples"_sid, 2));
    REQUIRE(Utils::Utf8ToNarrow(appleStr2) == "2 яблока");
    REQUIRE_NOTHROW(appleStrUnformatted = localizationManager.TranslationPlural(SidTrDomainTests, "apples"_sid, 2));
    REQUIRE_NOTHROW(appleStr2 = Localization::Functions::Format(appleStrUnformatted, 2));
    REQUIRE(Utils::Utf8ToNarrow(appleStr2) == "2 яблока");


    // try with english locale
    REQUIRE_NOTHROW(localizationManager.SetLocale(LocaleEnUTF8Keyword));
    REQUIRE_NOTHROW(localizationManager.Translate(KMP_TR_DOMAIN_TESTS, "{1} apple", "{1} apples", 1, "apples"_sid));

    REQUIRE_NOTHROW(appleStr0 = localizationManager.TranslationPluralFormatted(SidTrDomainTests, "apples"_sid, 0));
    REQUIRE(appleStr0 == "0 apples");
    REQUIRE_NOTHROW(appleStrUnformatted = localizationManager.TranslationPlural(SidTrDomainTests, "apples"_sid, 0));
    REQUIRE_NOTHROW(appleStr0 = Localization::Functions::Format(appleStrUnformatted, 0));
    REQUIRE(appleStr0 == "0 apples");

    REQUIRE_NOTHROW(appleStr1 = localizationManager.TranslationPluralFormatted(SidTrDomainTests, "apples"_sid, 1));
    REQUIRE(appleStr1 == "1 apple");
    REQUIRE_NOTHROW(appleStrUnformatted = localizationManager.TranslationPlural(SidTrDomainTests, "apples"_sid, 1));
    REQUIRE_NOTHROW(appleStr1 = Localization::Functions::Format(appleStrUnformatted, 1));
    REQUIRE(appleStr1 == "1 apple");

    REQUIRE_NOTHROW(appleStr11 = localizationManager.TranslationPluralFormatted(SidTrDomainTests, "apples"_sid, 11));
    REQUIRE(appleStr11 == "11 apples");
    REQUIRE_NOTHROW(appleStrUnformatted = localizationManager.TranslationPlural(SidTrDomainTests, "apples"_sid, 11));
    REQUIRE_NOTHROW(appleStr11 = Localization::Functions::Format(appleStrUnformatted, 11));
    REQUIRE(appleStr11 == "11 apples");

    // test after remove "Tests" domain
    REQUIRE_NOTHROW(ok = localizationManager.RemoveMessagesDomain(KMP_TR_DOMAIN_TESTS));
    REQUIRE(ok);

    REQUIRE_NOTHROW(appleStr0 = localizationManager.TranslationPluralFormatted(SidTrDomainTests, "apples"_sid, 0));
    REQUIRE(appleStr0.empty());
    REQUIRE_NOTHROW(appleStrUnformatted = localizationManager.TranslationPlural(SidTrDomainTests, "apples"_sid, 0));
    REQUIRE_NOTHROW(appleStr0 = Localization::Functions::Format(appleStrUnformatted, 0));
    REQUIRE(appleStr0.empty());
}
//--------------------------------------------------------------------------


TEST_CASE("Localization manager dictionaries with context plural", "[localization][locale]")
{
    LocalizationManager localizationManager;
    REQUIRE_NOTHROW(localizationManager.SetLocale(LocaleRuUTF8Keyword));
    const auto defaultTranslationsPath = Filesystem::ToGenericU8String(Filesystem::GetCurrentFilepath().append(LocalesDirectory));
    REQUIRE_NOTHROW(localizationManager.AddMessagesPath(defaultTranslationsPath));
    bool ok = false;
    REQUIRE_NOTHROW(ok = localizationManager.AddMessagesDomain(KMP_TR_DOMAIN_TESTS));
    REQUIRE(ok);

    TranslationStr contextStrUnformatted;
    TranslationStr contextStr0;
    TranslationStr contextStr1;
    TranslationStr contextStr2;
    TranslationStr contextStr5;
    TranslationStr contextStr11;
    TranslationStr contextStr21;

    // create only two forms for russian
    REQUIRE_NOTHROW(localizationManager.TranslateCtx(KMP_TR_DOMAIN_TESTS, "{1} context", "{1} contexts", 1, "Plural context", "contexts"_sid));

    // test with invalid context
    REQUIRE_NOTHROW(contextStr0 = localizationManager.TranslationPluralCtxFormatted(SidTrDomainTests, "CTX"_sid, 0));
    REQUIRE(contextStr0.empty());
    REQUIRE_NOTHROW(contextStrUnformatted = localizationManager.TranslationPluralCtx(SidTrDomainTests, "CTX"_sid, 0));
    REQUIRE_NOTHROW(contextStr0 = Localization::Functions::Format(contextStrUnformatted, 0));
    REQUIRE(contextStr0.empty());

    REQUIRE_NOTHROW(contextStr1 = localizationManager.TranslationPluralCtxFormatted(SidTrDomainTests, "CTX"_sid, 1));
    REQUIRE(contextStr1.empty());
    REQUIRE_NOTHROW(contextStrUnformatted = localizationManager.TranslationPluralCtx(SidTrDomainTests, "CTX"_sid, 1));
    REQUIRE_NOTHROW(contextStr1 = Localization::Functions::Format(contextStrUnformatted, 1));
    REQUIRE(contextStr1.empty());

    // test with valid context
    REQUIRE_NOTHROW(contextStr0 = localizationManager.TranslationPluralCtxFormatted(SidTrDomainTests, "contexts"_sid, 0));
    REQUIRE(Utils::Utf8ToNarrow(contextStr0) == "0 контекстов");
    REQUIRE_NOTHROW(contextStrUnformatted = localizationManager.TranslationPluralCtx(SidTrDomainTests, "contexts"_sid, 0));
    REQUIRE_NOTHROW(contextStr0 = Localization::Functions::Format(contextStrUnformatted, 0));
    REQUIRE(Utils::Utf8ToNarrow(contextStr0) == "0 контекстов");

    REQUIRE_NOTHROW(contextStr1 = localizationManager.TranslationPluralCtxFormatted(SidTrDomainTests, "contexts"_sid, 1));
    REQUIRE(Utils::Utf8ToNarrow(contextStr1) == "1 контекст");
    REQUIRE_NOTHROW(contextStrUnformatted = localizationManager.TranslationPluralCtx(SidTrDomainTests, "contexts"_sid, 1));
    REQUIRE_NOTHROW(contextStr1 = Localization::Functions::Format(contextStrUnformatted, 1));
    REQUIRE(Utils::Utf8ToNarrow(contextStr1) == "1 контекст");

    REQUIRE_NOTHROW(contextStr5 = localizationManager.TranslationPluralCtxFormatted(SidTrDomainTests, "contexts"_sid, 5));
    REQUIRE(Utils::Utf8ToNarrow(contextStr5) == "5 контекстов");
    REQUIRE_NOTHROW(contextStrUnformatted = localizationManager.TranslationPluralCtx(SidTrDomainTests, "contexts"_sid, 5));
    REQUIRE_NOTHROW(contextStr5 = Localization::Functions::Format(contextStrUnformatted, 5));
    REQUIRE(Utils::Utf8ToNarrow(contextStr5) == "5 контекстов");

    REQUIRE_NOTHROW(contextStr2 = localizationManager.TranslationPluralCtxFormatted(SidTrDomainTests, "contexts"_sid, 2));
    REQUIRE(Utils::Utf8ToNarrow(contextStr2) == "2 контекста");
    REQUIRE_NOTHROW(contextStrUnformatted = localizationManager.TranslationPluralCtx(SidTrDomainTests, "contexts"_sid, 2));
    REQUIRE_NOTHROW(contextStr2 = Localization::Functions::Format(contextStrUnformatted, 2));
    REQUIRE(Utils::Utf8ToNarrow(contextStr2) == "2 контекста");

    REQUIRE_NOTHROW(contextStr11 = localizationManager.TranslationPluralCtxFormatted(SidTrDomainTests, "contexts"_sid, 11));
    REQUIRE(Utils::Utf8ToNarrow(contextStr11) == "11 контекстов");
    REQUIRE_NOTHROW(contextStrUnformatted = localizationManager.TranslationPluralCtx(SidTrDomainTests, "contexts"_sid, 11));
    REQUIRE_NOTHROW(contextStr11 = Localization::Functions::Format(contextStrUnformatted, 11));
    REQUIRE(Utils::Utf8ToNarrow(contextStr11) == "11 контекстов");

    REQUIRE_NOTHROW(contextStr21 = localizationManager.TranslationPluralCtxFormatted(SidTrDomainTests, "contexts"_sid, 21));
    REQUIRE(Utils::Utf8ToNarrow(contextStr21) == "21 контекст");
    REQUIRE_NOTHROW(contextStrUnformatted = localizationManager.TranslationPluralCtx(SidTrDomainTests, "contexts"_sid, 21));
    REQUIRE_NOTHROW(contextStr21 = Localization::Functions::Format(contextStrUnformatted, 21));
    REQUIRE(Utils::Utf8ToNarrow(contextStr21) == "21 контекст");
}
//--------------------------------------------------------------------------


TEST_CASE("Localization manager translate from other locale", "[localization][locale]")
{
    LocalizationManager localizationManager;
    REQUIRE_NOTHROW(localizationManager.SetLocale(LocaleEnUTF8Keyword));
    const auto defaultTranslationsPath = Filesystem::ToGenericU8String(Filesystem::GetCurrentFilepath().append(LocalesDirectory));
    REQUIRE_NOTHROW(localizationManager.AddMessagesPath(defaultTranslationsPath));
    bool ok = false;
    REQUIRE_NOTHROW(ok = localizationManager.AddMessagesDomain(KMP_TR_DOMAIN_TESTS));
    REQUIRE(ok);

    const auto yesStrTranslatedToRussian = localizationManager.Translation(KMP_TR_DOMAIN_TESTS, "Yes", LocaleRuUTF8Keyword);
    REQUIRE(Utils::Utf8ToNarrow(yesStrTranslatedToRussian) == "Да");

    auto yesStrCurrentLocale = std::string();
    REQUIRE_NOTHROW(yesStrCurrentLocale = Localization::Functions::Translate(KMP_TR_DOMAIN_TESTS, "Yes"));
    REQUIRE(yesStrCurrentLocale == "Yes");

    std::string appleStrForm1;
    std::string appleStrForm2;
    std::string appleStrForm3;
    REQUIRE_NOTHROW(appleStrForm1 = Localization::Functions::Format(Localization::Functions::Translate(KMP_TR_DOMAIN_TESTS, "{1} apple", "{1} apples", 1), 1));
    REQUIRE_NOTHROW(appleStrForm2 = Localization::Functions::Format(Localization::Functions::Translate(KMP_TR_DOMAIN_TESTS, "{1} apple", "{1} apples", 2), 2));
    REQUIRE_NOTHROW(appleStrForm3 = Localization::Functions::Format(Localization::Functions::Translate(KMP_TR_DOMAIN_TESTS, "{1} apple", "{1} apples", 5), 5));
    REQUIRE(appleStrForm1 == "1 apple");
    REQUIRE(appleStrForm2 == "2 apples");
    REQUIRE(appleStrForm3 == "5 apples");

    std::string appleStrForm1Russian;
    std::string appleStrForm2Russian;
    std::string appleStrForm3Russian;
    REQUIRE_NOTHROW(appleStrForm1Russian = localizationManager.Translation(KMP_TR_DOMAIN_TESTS, "{1} apple", "{1} apples", 1, LocaleRuUTF8Keyword));
    REQUIRE_NOTHROW(appleStrForm2Russian = localizationManager.Translation(KMP_TR_DOMAIN_TESTS, "{1} apple", "{1} apples", 2, LocaleRuUTF8Keyword));
    REQUIRE_NOTHROW(appleStrForm3Russian = localizationManager.Translation(KMP_TR_DOMAIN_TESTS, "{1} apple", "{1} apples", 5, LocaleRuUTF8Keyword));
    REQUIRE(Utils::Utf8ToNarrow(appleStrForm1Russian) == "1 яблоко");
    REQUIRE(Utils::Utf8ToNarrow(appleStrForm2Russian) == "2 яблока");
    REQUIRE(Utils::Utf8ToNarrow(appleStrForm3Russian) == "5 яблок");

    std::string openVerbStr;
    REQUIRE_NOTHROW(openVerbStr = Localization::Functions::TranslateCtx(KMP_TR_DOMAIN_TESTS, "Open", "Verb"));
    REQUIRE(openVerbStr == "Open");

    std::string openVerbStrRussian;
    REQUIRE_NOTHROW(openVerbStrRussian = localizationManager.TranslationCtx(KMP_TR_DOMAIN_TESTS, "Open", "Verb", LocaleRuUTF8Keyword));
    REQUIRE(Utils::Utf8ToNarrow(openVerbStrRussian) == "Открыть");

    std::string contextStr;
    REQUIRE_NOTHROW(contextStr = Localization::Functions::Format(Localization::Functions::TranslateCtx(KMP_TR_DOMAIN_TESTS, "{1} context", "{1} contexts", 1, "Plural context"), 1));
    REQUIRE(contextStr == "1 context");

    std::string contextStr1Russian;
    std::string contextStr2Russian;
    std::string contextStr5Russian;
    REQUIRE_NOTHROW(contextStr1Russian = localizationManager.TranslationCtx(KMP_TR_DOMAIN_TESTS, "{1} context", "{1} contexts", 1, "Plural context", LocaleRuUTF8Keyword));
    REQUIRE_NOTHROW(contextStr2Russian = localizationManager.TranslationCtx(KMP_TR_DOMAIN_TESTS, "{1} context", "{1} contexts", 2, "Plural context", LocaleRuUTF8Keyword));
    REQUIRE_NOTHROW(contextStr5Russian = localizationManager.TranslationCtx(KMP_TR_DOMAIN_TESTS, "{1} context", "{1} contexts", 5, "Plural context", LocaleRuUTF8Keyword));
    REQUIRE(Utils::Utf8ToNarrow(contextStr1Russian) == "1 контекст");
    REQUIRE(Utils::Utf8ToNarrow(contextStr2Russian) == "2 контекста");
    REQUIRE(Utils::Utf8ToNarrow(contextStr5Russian) == "5 контекстов");
}
//--------------------------------------------------------------------------


TEST_CASE("Localization manager deferred translations", "[localization][locale]")
{
    Localization::Functions::TranslateDefer("Deferred");
    Localization::Functions::TranslateDefer("Deferred {1} text", "Deferred {1} texts");
    Localization::Functions::TranslateCtxDefer("Other deferred text", "contexted");
    Localization::Functions::TranslateCtxDefer("Other deferred {1} text", "Other deferred {1} texts", "contexted");

    LocalizationManager localizationManager;
    REQUIRE_NOTHROW(localizationManager.SetLocale(LocaleRuUTF8Keyword));
    const auto defaultTranslationsPath = Filesystem::ToGenericU8String(Filesystem::GetCurrentFilepath().append(LocalesDirectory));
    REQUIRE_NOTHROW(localizationManager.AddMessagesPath(defaultTranslationsPath));
    bool ok = false;
    REQUIRE_NOTHROW(ok = localizationManager.AddMessagesDomain(KMP_TR_DOMAIN_TESTS));
    REQUIRE(ok);

    TranslationStr deferredStr;
    const TranslationStr deferredStrArgument = "Deferred";
    const TranslationStr deferredPluralArgumentSingle = "Deferred {1} text";
    const TranslationStr deferredPluralArgumentPlural = "Deferred {1} texts";
    const TranslationStr ctxDeferredStrArgument = "Other deferred text";
    const TranslationStr ctxDeferredStrArgumentSingle = "Other deferred {1} text";
    const TranslationStr ctxDeferredStrArgumentPlural = "Other deferred {1} texts";
    const TranslationStr ctxDeferredContextArgument = "contexted";

    REQUIRE_NOTHROW(localizationManager.Translate(KMP_TR_DOMAIN_TESTS, deferredStrArgument));
    REQUIRE_NOTHROW(deferredStr = localizationManager.Translation(SidTrDomainTests, "Deferred"_sid));
    REQUIRE(Utils::Utf8ToNarrow(deferredStr) == "Отложено");

    REQUIRE_NOTHROW(localizationManager.Translate(KMP_TR_DOMAIN_TESTS, deferredPluralArgumentSingle, deferredPluralArgumentPlural, 1, "DeferredPlural"_sid));
    REQUIRE_NOTHROW(deferredStr = localizationManager.TranslationPluralFormatted(SidTrDomainTests, "DeferredPlural"_sid, 0));
    REQUIRE(Utils::Utf8ToNarrow(deferredStr) == "Отложено 0 текстов");
    REQUIRE_NOTHROW(deferredStr = localizationManager.TranslationPluralFormatted(SidTrDomainTests, "DeferredPlural"_sid, 1));
    REQUIRE(Utils::Utf8ToNarrow(deferredStr) == "Отложен 1 текст");
    REQUIRE_NOTHROW(deferredStr = localizationManager.TranslationPluralFormatted(SidTrDomainTests, "DeferredPlural"_sid, 22));
    REQUIRE(Utils::Utf8ToNarrow(deferredStr) == "Отложено 22 текста");

    REQUIRE_NOTHROW(localizationManager.TranslateCtx(KMP_TR_DOMAIN_TESTS, ctxDeferredStrArgument, ctxDeferredContextArgument, "DeferredCtx"_sid));
    REQUIRE_NOTHROW(deferredStr = localizationManager.TranslationCtx(SidTrDomainTests, "DeferredCtx"_sid));
    REQUIRE(Utils::Utf8ToNarrow(deferredStr) == "Другой отложенный текст");

    REQUIRE_NOTHROW(localizationManager.TranslateCtx(KMP_TR_DOMAIN_TESTS, ctxDeferredStrArgumentSingle, ctxDeferredStrArgumentPlural, 0, ctxDeferredContextArgument, "DeferredCtxPlural"_sid));
    REQUIRE_NOTHROW(deferredStr = localizationManager.TranslationPluralCtxFormatted(SidTrDomainTests, "DeferredCtxPlural"_sid, 0));
    REQUIRE(Utils::Utf8ToNarrow(deferredStr) == "Еще отложено 0 текстов");
    REQUIRE_NOTHROW(deferredStr = localizationManager.TranslationPluralCtxFormatted(SidTrDomainTests, "DeferredCtxPlural"_sid, 1));
    REQUIRE(Utils::Utf8ToNarrow(deferredStr) == "Еще отложен 1 текст");
    REQUIRE_NOTHROW(deferredStr = localizationManager.TranslationPluralCtxFormatted(SidTrDomainTests, "DeferredCtxPlural"_sid, 2));
    REQUIRE(Utils::Utf8ToNarrow(deferredStr) == "Еще отложено 2 текста");

    // test english locale
    REQUIRE_NOTHROW(localizationManager.SetLocale(LocaleEnUTF8Keyword));

    REQUIRE_NOTHROW(localizationManager.Translate(KMP_TR_DOMAIN_TESTS, deferredStrArgument));
    REQUIRE_NOTHROW(deferredStr = localizationManager.Translation(SidTrDomainTests, "Deferred"_sid));
    REQUIRE(deferredStr == "Deferred");

    REQUIRE_NOTHROW(localizationManager.Translate(KMP_TR_DOMAIN_TESTS, deferredPluralArgumentSingle, deferredPluralArgumentPlural, 1, "DeferredPlural"_sid));
    REQUIRE_NOTHROW(deferredStr = localizationManager.TranslationPluralFormatted(SidTrDomainTests, "DeferredPlural"_sid, 0));
    REQUIRE(deferredStr == "Deferred 0 texts");
    REQUIRE_NOTHROW(deferredStr = localizationManager.TranslationPluralFormatted(SidTrDomainTests, "DeferredPlural"_sid, 1));
    REQUIRE(deferredStr == "Deferred 1 text");
    REQUIRE_NOTHROW(deferredStr = localizationManager.TranslationPluralFormatted(SidTrDomainTests, "DeferredPlural"_sid, 22));
    REQUIRE(deferredStr == "Deferred 22 texts");

    REQUIRE_NOTHROW(localizationManager.TranslateCtx(KMP_TR_DOMAIN_TESTS, ctxDeferredStrArgument, ctxDeferredContextArgument, "DeferredCtx"_sid));
    REQUIRE_NOTHROW(deferredStr = localizationManager.TranslationCtx(SidTrDomainTests, "DeferredCtx"_sid));
    REQUIRE(deferredStr == "Other deferred text");

    REQUIRE_NOTHROW(localizationManager.TranslateCtx(KMP_TR_DOMAIN_TESTS, ctxDeferredStrArgumentSingle, ctxDeferredStrArgumentPlural, 0, ctxDeferredContextArgument, "DeferredCtxPlural"_sid));
    REQUIRE_NOTHROW(deferredStr = localizationManager.TranslationPluralCtxFormatted(SidTrDomainTests, "DeferredCtxPlural"_sid, 0));
    REQUIRE(deferredStr == "Other deferred 0 texts");
    REQUIRE_NOTHROW(deferredStr = localizationManager.TranslationPluralCtxFormatted(SidTrDomainTests, "DeferredCtxPlural"_sid, 1));
    REQUIRE(deferredStr == "Other deferred 1 text");
    REQUIRE_NOTHROW(deferredStr = localizationManager.TranslationPluralCtxFormatted(SidTrDomainTests, "DeferredCtxPlural"_sid, 2));
    REQUIRE(deferredStr == "Other deferred 2 texts");
}
//--------------------------------------------------------------------------