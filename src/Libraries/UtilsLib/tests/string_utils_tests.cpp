#include "Kmpleete/Base/platform.h"
#include "Kmpleete/Base/types_aliases.h"
#include "Kmpleete/Localization/localization_manager.h"
#include "Kmpleete/Utils/string_utils.h"

#include <catch2/catch_test_macros.hpp>


TEST_CASE("Concatenate empty", "[utils][string]")
{
    const auto result = Kmpleete::Utils::Concatenate("");
    REQUIRE(result.empty());
}

TEST_CASE("Concatenate empty multiple", "[utils][string]")
{
    const auto result = Kmpleete::Utils::Concatenate("", "", "");
    REQUIRE(result.empty());
}

TEST_CASE("Concatenate", "[utils][string]")
{
    auto result = Kmpleete::Utils::Concatenate("string", 123, "other_string", " ", '.');
    REQUIRE(result == "string123other_string .");

    result = Kmpleete::Utils::Concatenate(1L, 2UL, 3.3f, 4.4);
    REQUIRE(result == "123.34.4");

    result = Kmpleete::Utils::Concatenate(1UL, 2L, 3.0, 4.0f);
    REQUIRE(result == "1234");

    result = Kmpleete::Utils::Concatenate(1, ' ', 2, "", 'c');
    REQUIRE(result == "1 2c");

    result = Kmpleete::Utils::Concatenate(std::hex, 15);
    REQUIRE(result == "f");

    result = Kmpleete::Utils::Concatenate(std::hex, std::showbase, 15);
    REQUIRE(result == "0xf");

    result = Kmpleete::Utils::Concatenate(true, false, std::boolalpha, true, false);
    REQUIRE(result == "10truefalse");

    result = Kmpleete::Utils::Concatenate(nullptr);
    REQUIRE(result == "nullptr");

    result = Kmpleete::Utils::Concatenate(std::nullptr_t{});
    REQUIRE(result == "nullptr");

    result = Kmpleete::String("");
    result = Kmpleete::Utils::Concatenate(&result);
    REQUIRE(not result.empty());
}
//--------------------------------------------------------------------------


TEST_CASE("StringVectorToString empty vector - char delimiter", "[utils][string]")
{
    Kmpleete::StringVector vec;
    const auto result = Kmpleete::Utils::StringVectorToString(vec, '/');
    REQUIRE(result.empty());
}

TEST_CASE("StringVectorToString empty vector - string delimiter", "[utils][string]")
{
    Kmpleete::StringVector vec;
    const auto result = Kmpleete::Utils::StringVectorToString(vec, "-YAY-");
    REQUIRE(result.empty());
}

TEST_CASE("StringVectorToString - char delimiter", "[utils][string]")
{
    Kmpleete::StringVector vec{ "Hello", "World", "!" };
    const auto result = Kmpleete::Utils::StringVectorToString(vec, '/');
    REQUIRE(result == "/Hello/World/!");
}

TEST_CASE("StringVectorToString - string delimiter", "[utils][string]")
{
    Kmpleete::StringVector vec{ "Hello", "World", "!" };
    const auto result = Kmpleete::Utils::StringVectorToString(vec, "-YAY-");
    REQUIRE(result == "-YAY-Hello-YAY-World-YAY-!");
}

TEST_CASE("StringVectorToString with some empty strings - char delimiter", "[utils][string]")
{
    Kmpleete::StringVector vec{ "", "This", "", "Is", "Sparta", "" };
    const auto result = Kmpleete::Utils::StringVectorToString(vec, '/');
    REQUIRE(result == "/This/Is/Sparta");
}

TEST_CASE("StringVectorToString with some empty strings - string delimiter", "[utils][string]")
{
    Kmpleete::StringVector vec{ "", "This", "", "Is", "Sparta", "" };
    const auto result = Kmpleete::Utils::StringVectorToString(vec, "-YAY-");
    REQUIRE(result == "-YAY-This-YAY-Is-YAY-Sparta");
}

TEST_CASE("StringVectorToString with all empty strings - char delimiter", "[utils][string]")
{
    Kmpleete::StringVector vec{ "", "", "", "", "", "" };
    const auto result = Kmpleete::Utils::StringVectorToString(vec, '/');
    REQUIRE(result.empty());
}

TEST_CASE("StringVectorToString with all empty strings - string delimiter", "[utils][string]")
{
    Kmpleete::StringVector vec{ "", "", "", "", "", "" };
    const auto result = Kmpleete::Utils::StringVectorToString(vec, "-YAY-");
    REQUIRE(result.empty());
}

TEST_CASE("StringVectorToString single element - char delimiter", "[utils][string]")
{
    Kmpleete::StringVector vec{ "Alone" };
    auto result = Kmpleete::Utils::StringVectorToString(vec, ".");
    REQUIRE(result == ".Alone");

    result = Kmpleete::Utils::StringVectorToString(vec, ".", false);
    REQUIRE(result == "Alone");
}

TEST_CASE("StringVectorToString single element - string delimiter", "[utils][string]")
{
    Kmpleete::StringVector vec{ "Alone" };
    auto result = Kmpleete::Utils::StringVectorToString(vec, "Home ");
    REQUIRE(result == "Home Alone");

    result = Kmpleete::Utils::StringVectorToString(vec, "Home ", false);
    REQUIRE(result == "Alone");
}

TEST_CASE("StringVectorToString - empty delimiter", "[utils][string]")
{
    Kmpleete::StringVector vec{ "Harry", "Potter" };
    const auto result = Kmpleete::Utils::StringVectorToString(vec, "");
    REQUIRE(result == "HarryPotter");
}

TEST_CASE("StringVectorToString with some empty elements - empty delimiter", "[utils][string]")
{
    Kmpleete::StringVector vec{ "", "A", "B", "", "C", "", "", "D", "", "" };
    const auto result = Kmpleete::Utils::StringVectorToString(vec, "");
    REQUIRE(result == "ABCD");
}
//--------------------------------------------------------------------------


TEST_CASE("ToSStream empty", "[utils][string]")
{
    std::ostringstream oss;
    Kmpleete::Utils::ToSStream(oss, "");
    const auto result = oss.str();
    REQUIRE(result.empty());
}

TEST_CASE("ToSStream empty multiple", "[utils][string]")
{
    std::ostringstream oss;
    Kmpleete::Utils::ToSStream(oss, "", "", "");
    const auto result = oss.str();
    REQUIRE(result.empty());
}

TEST_CASE("ToSStream", "[utils][string]")
{
    std::ostringstream oss;
    Kmpleete::Utils::ToSStream(oss, "string", 123, "other_string", " ", '.');
    auto result = oss.str();
    REQUIRE(result == "string123other_string .");

    oss.str("");
    Kmpleete::Utils::ToSStream(oss, 1L, 2UL, 3.3f, 4.4);
    result = oss.str();
    REQUIRE(result == "123.34.4");

    oss.str("");
    Kmpleete::Utils::ToSStream(oss, 1UL, 2L, 3.0, 4.0f);
    result = oss.str();
    REQUIRE(result == "1234");

    oss.str("");
    Kmpleete::Utils::ToSStream(oss, 1, ' ', 2, "", 'c');
    result = oss.str();
    REQUIRE(result == "1 2c");

    oss.str("");
    Kmpleete::Utils::ToSStream(oss, std::hex, 15);
    result = oss.str();
    REQUIRE(result == "f");

    oss.str("");
    Kmpleete::Utils::ToSStream(oss, std::hex, std::showbase, 15);
    result = oss.str();
    REQUIRE(result == "0xf");

    oss.str("");
    Kmpleete::Utils::ToSStream(oss, std::noshowbase, true, false, std::boolalpha, true, false);
    result = oss.str();
    REQUIRE(result == "10truefalse");

    oss.str("");
    Kmpleete::Utils::ToSStream(oss, nullptr);
    result = oss.str();
    REQUIRE(result == "nullptr");

    oss.str("");
    Kmpleete::Utils::ToSStream(oss, std::nullptr_t{});
    result = oss.str();
    REQUIRE(result == "nullptr");

    oss.str("");
    Kmpleete::Utils::ToSStream(oss, &result);
    result = oss.str();
    REQUIRE(not result.empty());
}
//--------------------------------------------------------------------------


TEST_CASE("Utf8ToNarrow english", "[utils][string]")
{
    auto localizationManager = Kmpleete::Localization::LocalizationManager();
    localizationManager.SetLocale("ru_RU.UTF8");

    const auto englishString = Kmpleete::String("bear");
    REQUIRE(englishString.size() == Kmpleete::SizeT(4));
    const auto fromUtf8 = Kmpleete::Utils::Utf8ToNarrow(englishString);
    REQUIRE(englishString == fromUtf8);
}

TEST_CASE("Utf8ToNarrow cyrillic", "[utils][string]")
{
    auto localizationManager = Kmpleete::Localization::LocalizationManager();
    localizationManager.SetLocale("ru_RU.UTF8");

    auto cyrillicStr = Kmpleete::String("абв");
    if (cyrillicStr.size() != Kmpleete::SizeT(3)) // file is in UTF
    {
        REQUIRE(cyrillicStr.size() == Kmpleete::SizeT(6));

        const auto fromUtf8 = Kmpleete::Utils::Utf8ToNarrow(cyrillicStr);
#if defined (KMP_PLATFORM_WINDOWS)
        // assuming Windows1251 code page
        REQUIRE((fromUtf8.size() == Kmpleete::SizeT(3) &&
            static_cast<unsigned char>(fromUtf8[0]) == 0xE0 &&
            static_cast<unsigned char>(fromUtf8[1]) == 0xE1 &&
            static_cast<unsigned char>(fromUtf8[2]) == 0xE2));
#else
        // assuming UTF8 code page
        REQUIRE((fromUtf8.size() == Kmpleete::SizeT(6) && fromUtf8 == cyrillicStr));
#endif
    }

    cyrillicStr = Kmpleete::String({ 
        static_cast<char>(0xD0),static_cast<char>(0xB3), 
        static_cast<char>(0xD0),static_cast<char>(0xB4), 
        static_cast<char>(0xD0),static_cast<char>(0xB5)});

    const auto fromUtf8 = Kmpleete::Utils::Utf8ToNarrow(cyrillicStr);
#if defined (KMP_PLATFORM_WINDOWS)
    // assuming Windows1251 code page
    REQUIRE((fromUtf8.size() == Kmpleete::SizeT(3) &&
        static_cast<unsigned char>(fromUtf8[0]) == 0xE3 &&
        static_cast<unsigned char>(fromUtf8[1]) == 0xE4 &&
        static_cast<unsigned char>(fromUtf8[2]) == 0xE5));
#else
    // assuming UTF8 code page
    REQUIRE((fromUtf8.size() == Kmpleete::SizeT(6) && fromUtf8 == cyrillicStr));
#endif
}

TEST_CASE("Utf8ToNarrow mixed", "[utils][string]")
{
    auto localizationManager = Kmpleete::Localization::LocalizationManager();
    localizationManager.SetLocale("ru_RU.UTF8");

    const auto mixedString = Kmpleete::String("bear абв");
    if (mixedString.size() != Kmpleete::SizeT(8)) // file is in UTF
    {
        REQUIRE(mixedString.size() == Kmpleete::SizeT(4 + 1 + 6));

        const auto fromUtf8 = Kmpleete::Utils::Utf8ToNarrow(mixedString);
#if defined (KMP_PLATFORM_WINDOWS)
        // assuming Windows1251 code page
        REQUIRE((fromUtf8.size() == Kmpleete::SizeT(8) &&
            static_cast<unsigned char>(fromUtf8[0]) == 98 &&
            static_cast<unsigned char>(fromUtf8[1]) == 101 &&
            static_cast<unsigned char>(fromUtf8[2]) == 97 &&
            static_cast<unsigned char>(fromUtf8[3]) == 114 &&
            static_cast<unsigned char>(fromUtf8[4]) == 32 &&
            static_cast<unsigned char>(fromUtf8[5]) == 0xE0 &&
            static_cast<unsigned char>(fromUtf8[6]) == 0xE1 &&
            static_cast<unsigned char>(fromUtf8[7]) == 0xE2));
#else
        // assuming UTF8 code page
        REQUIRE((fromUtf8.size() == Kmpleete::SizeT(11) && fromUtf8 == mixedString));
#endif
    }
}
//--------------------------------------------------------------------------


TEST_CASE("NarrowToUtf8 english", "[utils][string]")
{
    auto localizationManager = Kmpleete::Localization::LocalizationManager();
    localizationManager.SetLocale("ru_RU.UTF8");

    const auto englishString = Kmpleete::String("bear");
    REQUIRE(englishString.size() == Kmpleete::SizeT(4));
    const auto toUtf8 = Kmpleete::Utils::NarrowToUtf8(englishString);
    REQUIRE(englishString == toUtf8);
}

TEST_CASE("NarrowToUtf8 cyrillic", "[utils][string]")
{
    auto localizationManager = Kmpleete::Localization::LocalizationManager();
    localizationManager.SetLocale("ru_RU.UTF8");

    const auto cyrillicStr = Kmpleete::String({ static_cast<char>(0xE0), static_cast<char>(0xE1), static_cast<char>(0xE2) });
    const auto toUtf8 = Kmpleete::Utils::NarrowToUtf8(cyrillicStr);
#if defined (KMP_PLATFORM_WINDOWS)
    REQUIRE((toUtf8.size() == Kmpleete::SizeT(6) &&
        static_cast<unsigned char>(toUtf8[0]) == 0xD0 && static_cast<unsigned char>(toUtf8[1]) == 0xB0 &&
        static_cast<unsigned char>(toUtf8[2]) == 0xD0 && static_cast<unsigned char>(toUtf8[3]) == 0xB1 &&
        static_cast<unsigned char>(toUtf8[4]) == 0xD0 && static_cast<unsigned char>(toUtf8[5]) == 0xB2));
#else
    REQUIRE((toUtf8.size() == 3 && toUtf8 == cyrillicStr));
#endif
}

TEST_CASE("NarrowToUtf8 mixed", "[utils][string]")
{
    auto localizationManager = Kmpleete::Localization::LocalizationManager();
    localizationManager.SetLocale("ru_RU.UTF8");

    const auto mixedStr = Kmpleete::String({
        static_cast<char>(0xE0), 
        static_cast<char>(98),
        static_cast<char>(101),
        static_cast<char>(97),
        static_cast<char>(114), 
        static_cast<char>(32), 
        static_cast<char>(0xE1), 
        static_cast<char>(0xE2)});

    const auto toUtf8 = Kmpleete::Utils::NarrowToUtf8(mixedStr);
#if defined (KMP_PLATFORM_WINDOWS)
    REQUIRE((toUtf8.size() == Kmpleete::SizeT(11) &&
        static_cast<unsigned char>(toUtf8[0]) == 0xD0 && static_cast<unsigned char>(toUtf8[1]) == 0xB0 &&
        static_cast<unsigned char>(toUtf8[2]) == 98 &&
        static_cast<unsigned char>(toUtf8[3]) == 101 &&
        static_cast<unsigned char>(toUtf8[4]) == 97 &&
        static_cast<unsigned char>(toUtf8[5]) == 114 &&
        static_cast<unsigned char>(toUtf8[6]) == 32 &&
        static_cast<unsigned char>(toUtf8[7]) == 0xD0 && static_cast<unsigned char>(toUtf8[8]) == 0xB1 &&
        static_cast<unsigned char>(toUtf8[9]) == 0xD0 && static_cast<unsigned char>(toUtf8[10]) == 0xB2));
#else
    REQUIRE((toUtf8.size() == Kmpleete::SizeT(8) && toUtf8 == mixedStr));
#endif
}
//--------------------------------------------------------------------------


TEST_CASE("Conversion ping-pong Utf8", "[utils][string]")
{
    auto localizationManager = Kmpleete::Localization::LocalizationManager();
    localizationManager.SetLocale("ru_RU.UTF8");

    const auto str = Kmpleete::String("12 test абв АБ_В!\"№;%:?*");
    if (str.size() != Kmpleete::SizeT(24))
    {
        REQUIRE(str.size() == Kmpleete::SizeT(32));
        REQUIRE(str == Kmpleete::Utils::NarrowToUtf8(Kmpleete::Utils::Utf8ToNarrow(str)));
    }
}
//--------------------------------------------------------------------------


TEST_CASE("NarrowToWide english", "[utils][string]")
{
    auto localizationManager = Kmpleete::Localization::LocalizationManager();
    localizationManager.SetLocale("ru_RU.UTF8");

    auto wstr = Kmpleete::Utils::NarrowToWide("basic");
    REQUIRE((wstr.size() == Kmpleete::SizeT(5) &&
        wstr[0] == 98 &&
        wstr[1] == 97 &&
        wstr[2] == 115 &&
        wstr[3] == 105 &&
        wstr[4] == 99));
}

TEST_CASE("NarrowToWide cyrillic", "[utils][string]")
{
    auto localizationManager = Kmpleete::Localization::LocalizationManager();
    localizationManager.SetLocale("ru_RU.UTF8");

#if defined (KMP_PLATFORM_WINDOWS)
    const auto narrow = Kmpleete::String({ static_cast<char>(0xE0), static_cast<char>(0xE1), static_cast<char>(0xE2) });
#else
    const auto narrow = Kmpleete::String({ static_cast<char>(0xD0), static_cast<char>(0xB0), 
                                          static_cast<char>(0xD0), static_cast<char>(0xB1),
                                          static_cast<char>(0xD0), static_cast<char>(0xB2) });
#endif
    const auto wstr = Kmpleete::Utils::NarrowToWide(narrow);
    REQUIRE((wstr.size() == Kmpleete::SizeT(3) &&
        wstr[0] == 0x430 &&
        wstr[1] == 0x431 &&
        wstr[2] == 0x432));
}

TEST_CASE("NarrowToWide mixed", "[utils][string]")
{
    auto localizationManager = Kmpleete::Localization::LocalizationManager();
    localizationManager.SetLocale("ru_RU.UTF8");

#if defined (KMP_PLATFORM_WINDOWS)
    const auto narrow = Kmpleete::String({ static_cast<char>(0xE0), 'a', 'b', 'c', static_cast<char>(0xE1), 'd', 'e' });
#else
    const auto narrow = Kmpleete::String({ static_cast<char>(0xD0), static_cast<char>(0xB0), 'a', 'b', 'c', static_cast<char>(0xD0), static_cast<char>(0xB1), 'd', 'e' });
#endif
    const auto wstr = Kmpleete::Utils::NarrowToWide(narrow);
    REQUIRE((wstr.size() == Kmpleete::SizeT(7) &&
        wstr[0] == 0x430 &&
        wstr[1] == 97 &&
        wstr[2] == 98 &&
        wstr[3] == 99 &&
        wstr[4] == 0x431 &&
        wstr[5] == 100 &&
        wstr[6] == 101));
}
//--------------------------------------------------------------------------


TEST_CASE("WideToNarrow english", "[utils][string]")
{
    auto localizationManager = Kmpleete::Localization::LocalizationManager();
    localizationManager.SetLocale("ru_RU.UTF8");

    const auto wstr = Kmpleete::WString(L"abc-def");
    const auto narrow = Kmpleete::Utils::WideToNarrow(wstr);
    REQUIRE(narrow == "abc-def");
}

TEST_CASE("WideToNarrow cyrillic", "[utils][string]")
{
    auto localizationManager = Kmpleete::Localization::LocalizationManager();
    localizationManager.SetLocale("ru_RU.UTF8");

    const auto wstr = Kmpleete::WString({ static_cast<wchar_t>(0x430), static_cast<wchar_t>(0x431), static_cast<wchar_t>(0x432) });
    const auto narrow = Kmpleete::Utils::WideToNarrow(wstr);
#if defined (KMP_PLATFORM_WINDOWS)
    REQUIRE((narrow.size() == Kmpleete::SizeT(3) &&
        static_cast<unsigned char>(narrow[0]) == 0xE0 &&
        static_cast<unsigned char>(narrow[1]) == 0xE1 &&
        static_cast<unsigned char>(narrow[2]) == 0xE2));
#else
    REQUIRE((narrow.size() == Kmpleete::SizeT(6) &&
        static_cast<unsigned char>(narrow[0]) == 0xD0 &&
        static_cast<unsigned char>(narrow[1]) == 0xB0 &&
        static_cast<unsigned char>(narrow[2]) == 0xD0 &&
        static_cast<unsigned char>(narrow[3]) == 0xB1 &&
        static_cast<unsigned char>(narrow[4]) == 0xD0 &&
        static_cast<unsigned char>(narrow[5]) == 0xB2));
#endif
}

TEST_CASE("WideToNarrow mixed", "[utils][string]")
{
    auto localizationManager = Kmpleete::Localization::LocalizationManager();
    localizationManager.SetLocale("ru_RU.UTF8");

    const auto wstr = Kmpleete::WString({ L'a', static_cast<wchar_t>(0x430), L'b', static_cast<wchar_t>(0x431), L'c', static_cast<wchar_t>(0x432) });
    const auto narrow = Kmpleete::Utils::WideToNarrow(wstr);
#if defined (KMP_PLATFORM_WINDOWS)
    REQUIRE((narrow.size() == Kmpleete::SizeT(6) &&
        static_cast<unsigned char>(narrow[0]) == 'a' &&
        static_cast<unsigned char>(narrow[1]) == 0xE0 && 
        static_cast<unsigned char>(narrow[2]) == 'b' &&
        static_cast<unsigned char>(narrow[3]) == 0xE1 &&
        static_cast<unsigned char>(narrow[4]) == 'c' &&
        static_cast<unsigned char>(narrow[5]) == 0xE2));
#else
    REQUIRE((narrow.size() == Kmpleete::SizeT(9) &&
        static_cast<unsigned char>(narrow[0]) == 'a' &&
        static_cast<unsigned char>(narrow[1]) == 0xD0 && 
        static_cast<unsigned char>(narrow[2]) == 0xB0 &&
        static_cast<unsigned char>(narrow[3]) == 'b' &&
        static_cast<unsigned char>(narrow[4]) == 0xD0 &&
        static_cast<unsigned char>(narrow[5]) == 0xB1 &&        
        static_cast<unsigned char>(narrow[6]) == 'c' &&
        static_cast<unsigned char>(narrow[7]) == 0xD0 &&
        static_cast<unsigned char>(narrow[8]) == 0xB2));
#endif
}
//--------------------------------------------------------------------------


TEST_CASE("Conversion ping-pong wide-narrow", "[utils][string]")
{
    auto localizationManager = Kmpleete::Localization::LocalizationManager();
    localizationManager.SetLocale("ru_RU.UTF8");

    const auto str = Kmpleete::String("12 test абв АБ_В!\"№;%:?*");
    if (str.size() != Kmpleete::SizeT(24))
    {
        REQUIRE(str.size() == Kmpleete::SizeT(32));
        REQUIRE(str == Kmpleete::Utils::WideToNarrow(Kmpleete::Utils::NarrowToWide(str)));
    }
}
//--------------------------------------------------------------------------


TEST_CASE("RegexReplace positive", "[utils][string]")
{
    auto str1 = Kmpleete::String("Test Test");
    REQUIRE_NOTHROW(str1 = Kmpleete::Utils::RegexReplace(str1, "Test", "TEST"));
    REQUIRE(str1 == "TEST TEST");

    auto str2 = Kmpleete::String("TestTest");
    REQUIRE_NOTHROW(str2 = Kmpleete::Utils::RegexReplace(str2, "Test", "TEST"));
    REQUIRE(str2 == "TESTTEST");

    auto str3 = Kmpleete::String("test test");
    REQUIRE_NOTHROW(str3 = Kmpleete::Utils::RegexReplace(str3, "Test", "TEST"));
    REQUIRE(str3 == "test test");

    auto str4 = Kmpleete::String("Test test");
    REQUIRE_NOTHROW(str4 = Kmpleete::Utils::RegexReplace(str4, "Test", "TEST"));
    REQUIRE(str4 == "TEST test");

    auto str5 = Kmpleete::String("Test Test");
    REQUIRE_NOTHROW(str5 = Kmpleete::Utils::RegexReplace(str5, "11", "22"));
    REQUIRE(str5 == "Test Test");

    auto str6 = Kmpleete::String("TEST test");
    REQUIRE_NOTHROW(str6 = Kmpleete::Utils::RegexReplace(str6, "[A-Z]", "_"));
    REQUIRE(str6 == "____ test");

    auto str7 = Kmpleete::String("TEST test");
    REQUIRE_NOTHROW(str7 = Kmpleete::Utils::RegexReplace(str7, "", "_"));
    REQUIRE(str7 == "_T_E_S_T_ _t_e_s_t_");

    auto str8 = Kmpleete::String("TEST test");
    REQUIRE_NOTHROW(str8 = Kmpleete::Utils::RegexReplace(str8, " ", "_"));
    REQUIRE(str8 == "TEST_test");

    auto str9 = Kmpleete::String("   test   test  ");
    REQUIRE_NOTHROW(str9 = Kmpleete::Utils::RegexReplace(str9, " +", " "));
    REQUIRE(str9 == " test test ");
}

TEST_CASE("RegexReplace negative", "[utils][string]")
{
    auto str1 = Kmpleete::String("TEST test");
    REQUIRE_NOTHROW(str1 = Kmpleete::Utils::RegexReplace(str1, "[A-\\]", "_"));
    REQUIRE(str1 == "TEST test");

    auto str2 = Kmpleete::String("TEST test");
    REQUIRE_NOTHROW(str2 = Kmpleete::Utils::RegexReplace(str2, "A-Z]", "_"));
    REQUIRE(str1 == "TEST test");

    auto str3 = Kmpleete::String("TEST test");
    REQUIRE_NOTHROW(str3 = Kmpleete::Utils::RegexReplace(str3, nullptr, "_"));
    REQUIRE(str3 == "TEST test");

    auto str4 = Kmpleete::String("TEST test");
    REQUIRE_NOTHROW(str4 = Kmpleete::Utils::RegexReplace(str4, "TEST", nullptr));
    REQUIRE(str4 == "TEST test");

    auto str5 = Kmpleete::String("TEST   test");
    REQUIRE_NOTHROW(str5 = Kmpleete::Utils::RegexReplace(str5, "\\ \\++", "_"));
    REQUIRE(str5 == "TEST   test");
}
//--------------------------------------------------------------------------