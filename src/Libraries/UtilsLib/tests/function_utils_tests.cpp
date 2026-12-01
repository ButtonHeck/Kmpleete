#include "Kmpleete/Utils/function_utils.h"
#include "Kmpleete/Base/functional.h"
#include "Kmpleete/Base/types_aliases.h"

#include <catch2/catch_test_macros.hpp>


TEST_CASE("GetArgsCount 0", "[utils][function]")
{
    REQUIRE(Kmpleete::Utils::GetArgsCount() == Kmpleete::SizeT(0));
}

TEST_CASE("GetArgsCount 1", "[utils][function]")
{
    const auto arg1 = 0;
    REQUIRE(Kmpleete::Utils::GetArgsCount(arg1) == Kmpleete::SizeT(1));
    REQUIRE(Kmpleete::Utils::GetArgsCount(nullptr) == Kmpleete::SizeT(1));
    REQUIRE(Kmpleete::Utils::GetArgsCount((arg1 ? arg1 : 42)) == Kmpleete::SizeT(1));
}

TEST_CASE("GetArgsCount 2", "[utils][function]")
{
    const auto arg1 = 0;
    const auto arg2 = "s";
    REQUIRE(Kmpleete::Utils::GetArgsCount(arg1, arg2) == Kmpleete::SizeT(2));
    REQUIRE(Kmpleete::Utils::GetArgsCount(nullptr, nullptr) == Kmpleete::SizeT(2));
}

TEST_CASE("GetArgsCount 3", "[utils][function]")
{
    const auto arg1 = 0;
    const auto arg2 = "s";
    const auto arg3 = 'c';
    REQUIRE(Kmpleete::Utils::GetArgsCount(arg1, arg2, arg3) == Kmpleete::SizeT(3));
}

TEST_CASE("GetArgsCount 4", "[utils][function]")
{
    struct S {};
    const auto arg1 = 0;
    const auto arg2 = "s";
    const auto arg3 = 'c';
    const auto arg4 = S();
    REQUIRE(Kmpleete::Utils::GetArgsCount(arg1, arg2, arg3, arg4) == Kmpleete::SizeT(4));
}
//--------------------------------------------------------------------------


TEST_CASE("KMP_BIND", "[utils][function]")
{
    using CallbackIntNoParamsFn = Kmpleete::Function<int()>;
    using CallbackIntParamsFn = Kmpleete::Function<int(int)>;

    struct CallbackTest
    {
        int CallbackReturn42() { return 42; }
        int CallbackReturnParam(int param) { return param; }

        void SetCallbacks()
        {
            callbackIntNoParams = KMP_BIND(CallbackReturn42);
            callbackIntParam = KMP_BIND(CallbackReturnParam);
        }

        void SetCallbacksNonClass(const CallbackIntNoParamsFn& noParamsFn, const CallbackIntParamsFn& paramFn)
        {
            callbackIntNoParams = noParamsFn;
            callbackIntParam = paramFn;
        }

        CallbackIntNoParamsFn callbackIntNoParams;
        CallbackIntParamsFn callbackIntParam;
    };

    struct Outer
    {
        int Return142() { return 142; }
        int ReturnParamX2(int param) { return param * 2; }

        void SetCallbacks(CallbackTest& callbackTest)
        {
            callbackTest.SetCallbacksNonClass(KMP_BIND(Outer::Return142), KMP_BIND(Outer::ReturnParamX2));
        }
    };

    CallbackTest t;
    REQUIRE_THROWS(t.callbackIntNoParams());
    REQUIRE_THROWS(t.callbackIntParam(69));

    t.SetCallbacks();
    REQUIRE(t.callbackIntNoParams() == 42);
    REQUIRE(t.callbackIntParam(69) == 69);

    Outer outer;
    outer.SetCallbacks(t);
    REQUIRE(t.callbackIntNoParams() == 142);
    REQUIRE(t.callbackIntParam(69) == (69 * 2));
}

static int Return555() { return 555; }
static int ReturnParamX2(int param) { return param * 2; }
TEST_CASE("KMP_BIND_FREE_FN", "[utils][function]")
{
    using CallbackIntNoParamsFn = Kmpleete::Function<int()>;
    using CallbackIntParamsFn = Kmpleete::Function<int(int)>;

    struct CallbackTest
    {
        void SetCallbacks()
        {
            callbackIntNoParams = KMP_BIND_FREE_FN(Return555);
            callbackIntParam = KMP_BIND_FREE_FN(ReturnParamX2);
        }

        CallbackIntNoParamsFn callbackIntNoParams;
        CallbackIntParamsFn callbackIntParam;
    };

    CallbackTest t;
    REQUIRE_THROWS(t.callbackIntNoParams());
    REQUIRE_THROWS(t.callbackIntParam(69));

    t.SetCallbacks();
    REQUIRE(t.callbackIntNoParams() == 555);
    REQUIRE(t.callbackIntParam(69) == (69 * 2));
}
//--------------------------------------------------------------------------