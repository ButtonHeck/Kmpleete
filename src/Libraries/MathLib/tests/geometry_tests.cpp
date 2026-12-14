#include "Kmpleete/Math/geometry.h"

#include <catch2/catch_test_macros.hpp>


TEST_CASE("Geometry GetCenter 2D tests", "[math][geometry]")
{
    using namespace Kmpleete::Math;

    Rect2I rectInt({ 0, 0 }, { 10, 10 });
    Point2I centerInt = rectInt.GetCenter();
    REQUIRE((centerInt.x == 5 && centerInt.y == 5));

    rectInt = Rect2I({ -20, -20 }, { 40, 40 });
    centerInt = rectInt.GetCenter();
    REQUIRE((centerInt.x == 0 && centerInt.y == 0));

    rectInt = Rect2I({ 0, 0 }, { -10, -10 });
    centerInt = rectInt.GetCenter();
    REQUIRE((centerInt.x == -5 && centerInt.y == -5));

    rectInt = Rect2I({ -20, 100 }, { 40, -10 });
    centerInt = rectInt.GetCenter();
    REQUIRE((centerInt.x == 0 && centerInt.y == 95));

    rectInt = Rect2I({ 11, 11 }, { 5, 5 });
    centerInt = rectInt.GetCenter();
    REQUIRE((centerInt.x == 13/*.5*/ && centerInt.y == 13/*.5*/));

    rectInt = Rect2I({ 9, 9 }, { 0, 0 });
    centerInt = rectInt.GetCenter();
    REQUIRE((centerInt.x == 9 && centerInt.y == 9));

    Rect2I rectInt2 = Rect2I({ 9, 9 }, { 0, 0 });
    Rect2I rectInt3 = Rect2I({ 9, 9 }, { 100, 100 });
    REQUIRE(rectInt == rectInt2);
    REQUIRE(rectInt != rectInt3);


    Rect2F rectFloat({ 0.0f, 0.0f }, { 10.0f, 10.0f });
    Point2F centerFloat = rectFloat.GetCenter();
    REQUIRE((centerFloat.x == 5.0f && centerFloat.y == 5.0f));

    rectFloat = Rect2F({ -20.0f, -20.0f }, { 40.0f, 40.0f });
    centerFloat = rectFloat.GetCenter();
    REQUIRE((centerFloat.x == 0.0f && centerFloat.y == 0.0f));

    rectFloat = Rect2F({ 0.0f, 0.0f }, { -10.0f, -10.0f });
    centerFloat = rectFloat.GetCenter();
    REQUIRE((centerFloat.x == -5.0f && centerFloat.y == -5.0f));

    rectFloat = Rect2F({ -20.0f, 100.0f }, { 40.0f, -10.0f });
    centerFloat = rectFloat.GetCenter();
    REQUIRE((centerFloat.x == 0.0f && centerFloat.y == 95.0f));

    rectFloat = Rect2F({ 11.0f, 11.0f }, { 5.0f, 5.0f });
    centerFloat = rectFloat.GetCenter();
    REQUIRE((centerFloat.x == 13.5f && centerFloat.y == 13.5f));

    rectFloat = Rect2F({ 9.0f, 9.0f }, { 0.0f, 0.0f });
    centerFloat = rectFloat.GetCenter();
    REQUIRE((centerFloat.x == 9.0f && centerFloat.y == 9.0f));

    Rect2F rectFloat2 = Rect2F({ 9.0f, 9.0f }, { 0.0f, 0.0f });
    Rect2F rectFloat3 = Rect2F({ 9.0f, 9.0f }, { 100.0f, 100.0f });
    REQUIRE(rectFloat == rectFloat2);
    REQUIRE(rectFloat != rectFloat3);
}

TEST_CASE("Geometry GetCenter 3D tests", "[math][geometry]")
{
    using namespace Kmpleete::Math;

    Rect3I rectInt({ 0, 0, 0 }, { 10, 10, 10 });
    Point3I centerInt = rectInt.GetCenter();
    REQUIRE((centerInt.x == 5 && centerInt.y == 5 && centerInt.z == 5));

    rectInt = Rect3I({ -20, -20, -20 }, { 40, 40, 40 });
    centerInt = rectInt.GetCenter();
    REQUIRE((centerInt.x == 0 && centerInt.y == 0 && centerInt.z == 0));

    rectInt = Rect3I({ 0, 0, 0 }, { -10, -10, -10 });
    centerInt = rectInt.GetCenter();
    REQUIRE((centerInt.x == -5 && centerInt.y == -5 && centerInt.z == -5));

    rectInt = Rect3I({ -20, 100, 200 }, { 40, -10, 40 });
    centerInt = rectInt.GetCenter();
    REQUIRE((centerInt.x == 0 && centerInt.y == 95 && centerInt.z == 220));

    rectInt = Rect3I({ 11, 11, 11 }, { 5, 5, 5 });
    centerInt = rectInt.GetCenter();
    REQUIRE((centerInt.x == 13/*.5*/ && centerInt.y == 13/*.5*/ && centerInt.z == 13/*.5*/));

    rectInt = Rect3I({ 9, 9, 9 }, { 0, 0, 0 });
    centerInt = rectInt.GetCenter();
    REQUIRE((centerInt.x == 9 && centerInt.y == 9 && centerInt.z == 9));

    Rect3I rectInt2 = Rect3I({ 9, 9, 9 }, { 0, 0, 0 });
    Rect3I rectInt3 = Rect3I({ 9, 9, 9 }, { 10, 10, 10 });
    REQUIRE(rectInt == rectInt2);
    REQUIRE(rectInt != rectInt3);


    Rect3F rectFloat({ 0.0f, 0.0f, 0.0f }, { 10.0f, 10.0f, 10.0f });
    Point3F centerFloat = rectFloat.GetCenter();
    REQUIRE((centerFloat.x == 5.0f && centerFloat.y == 5.0f && centerFloat.z == 5.0f));

    rectFloat = Rect3F({ -20.0f, -20.0f, -20.0f }, { 40.0f, 40.0f, 40.0f });
    centerFloat = rectFloat.GetCenter();
    REQUIRE((centerFloat.x == 0.0f && centerFloat.y == 0.0f && centerFloat.z == 0.0f));

    rectFloat = Rect3F({ 0.0f, 0.0f, 0.0f }, { -10.0f, -10.0f, -10.0f });
    centerFloat = rectFloat.GetCenter();
    REQUIRE((centerFloat.x == -5.0f && centerFloat.y == -5.0f && centerFloat.z == -5.0f));

    rectFloat = Rect3F({ -20.0f, 100.0f, 200.0f }, { 40.0f, -10.0f, 40.0f });
    centerFloat = rectFloat.GetCenter();
    REQUIRE((centerFloat.x == 0.0f && centerFloat.y == 95.0f && centerFloat.z == 220.0f));

    rectFloat = Rect3F({ 11.0f, 11.0f, 11.0f }, { 5.0f, 5.0f, 5.0f });
    centerFloat = rectFloat.GetCenter();
    REQUIRE((centerFloat.x == 13.5f && centerFloat.y == 13.5f && centerFloat.z == 13.5f));

    rectFloat = Rect3F({ 9.0f, 9.0f, 9.0f }, { 0.0f, 0.0f, 0.0f });
    centerFloat = rectFloat.GetCenter();
    REQUIRE((centerFloat.x == 9.0f && centerFloat.y == 9.0f && centerFloat.z == 9.0f));

    Rect3F rectFloat2 = Rect3F({ 9.0f, 9.0f, 9.0f }, { 0.0f, 0.0f, 0.0f });
    Rect3F rectFloat3 = Rect3F({ 9.0f, 9.0f, 9.0f }, { 10.0f, 10.0f, 10.0f });
    REQUIRE(rectFloat == rectFloat2);
    REQUIRE(rectFloat != rectFloat3);
}
//--------------------------------------------------------------------------


TEST_CASE("Geometry ContainsPoint 2D tests", "[math][geometry]")
{
    using namespace Kmpleete::Math;

    Rect2I rectInt({ 0, 0 }, { 10, 10 });
    Point2I point(5, 5);
    REQUIRE(rectInt.ContainsPoint(point));

    point = Point2I(10, 10);
    REQUIRE(rectInt.ContainsPoint(point));

    point = Point2I(5, 11);
    REQUIRE_FALSE(rectInt.ContainsPoint(point));

    point = Point2I(-10, 5);
    REQUIRE_FALSE(rectInt.ContainsPoint(point));

    rectInt = Rect2I({ 10, 10 }, { 10, 10 });
    point = Point2I(5, 5);
    REQUIRE_FALSE(rectInt.ContainsPoint(point));

    point = Point2I(20, 10);
    REQUIRE(rectInt.ContainsPoint(point));

    point = Point2I(100, 100);
    REQUIRE_FALSE(rectInt.ContainsPoint(point));

    point = Point2I(-15, -15);
    REQUIRE_FALSE(rectInt.ContainsPoint(point));

    rectInt = Rect2I({ 10, 10 }, { -20, -20 });
    point = Point2I(0, 0);
    REQUIRE(rectInt.ContainsPoint(point));

    point = Point2I(-10, 10);
    REQUIRE(rectInt.ContainsPoint(point));

    point = Point2I(-10, 11);
    REQUIRE_FALSE(rectInt.ContainsPoint(point));

    rectInt = Rect2I({ 0, 0 }, { 0, 0 });
    point = Point2I(0, 0);
    REQUIRE(rectInt.ContainsPoint(point));

    point = Point2I(1, 0);
    REQUIRE_FALSE(rectInt.ContainsPoint(point));

    point = Point2I(0, -1);
    REQUIRE_FALSE(rectInt.ContainsPoint(point));


    Rect2F rectFloat({ 0.0f, 0.0f }, { 10.0f, 10.0f });
    Point2F pointF(5.0f, 5.0f);
    REQUIRE(rectFloat.ContainsPoint(pointF));

    pointF = Point2F(10.0f, 10.0f);
    REQUIRE(rectFloat.ContainsPoint(pointF));

    pointF = Point2F(5.0f, 11.0f);
    REQUIRE_FALSE(rectFloat.ContainsPoint(pointF));

    pointF = Point2F(-10.0f, 5.0f);
    REQUIRE_FALSE(rectFloat.ContainsPoint(pointF));

    rectFloat = Rect2F({ 10.0f, 10.0f }, { 10.0f, 10.0f });
    pointF = Point2F(5.0f, 5.0f);
    REQUIRE_FALSE(rectFloat.ContainsPoint(pointF));

    pointF = Point2F(20.0f, 10.0f);
    REQUIRE(rectFloat.ContainsPoint(pointF));

    pointF = Point2F(100.0f, 100.0f);
    REQUIRE_FALSE(rectFloat.ContainsPoint(pointF));

    pointF = Point2F(-15.0f, -15.0f);
    REQUIRE_FALSE(rectFloat.ContainsPoint(pointF));

    rectFloat = Rect2F({ 10.0f, 10.0f }, { -20.0f, -20.0f });
    pointF = Point2F(0.0f, 0.0f);
    REQUIRE(rectFloat.ContainsPoint(pointF));

    pointF = Point2F(-10.0f, 10.0f);
    REQUIRE(rectFloat.ContainsPoint(pointF));

    pointF = Point2F(-10.0f, 11.0f);
    REQUIRE_FALSE(rectFloat.ContainsPoint(pointF));

    rectFloat = Rect2F({ 0.0f, 0.0f }, { 0.0f, 0.0f });
    pointF = Point2F(0.0f, 0.0f);
    REQUIRE(rectFloat.ContainsPoint(pointF));

    pointF = Point2F(1.0f, 0.0f);
    REQUIRE_FALSE(rectFloat.ContainsPoint(pointF));

    pointF = Point2F(0.0f, -1.0f);
    REQUIRE_FALSE(rectFloat.ContainsPoint(pointF));
}

TEST_CASE("Geometry ContainsPoint 2D with offset tests", "[math][geometry]")
{
    using namespace Kmpleete::Math;

    Rect2I rectInt({ 0, 0 }, { 10, 10 });
    Point2I point(11, 5);
    REQUIRE(rectInt.ContainsPoint(point, 1));
    
    point = Point2I(12, 5);
    REQUIRE_FALSE(rectInt.ContainsPoint(point, 1));
    
    point = Point2I(9, 5);
    REQUIRE(rectInt.ContainsPoint(point, -1));
    
    point = Point2I(1, 5);
    REQUIRE(rectInt.ContainsPoint(point, -1));
    
    point = Point2I(10, 10);
    REQUIRE(rectInt.ContainsPoint(point, 0));
    
    point = Point2I(11, 10);
    REQUIRE_FALSE(rectInt.ContainsPoint(point, 0));
    

    Rect2F rectFloat({ 0.0f, 0.0f }, { 10.0f, 10.0f });
    Point2F pointF(10.5f, 5.0f);
    REQUIRE(rectFloat.ContainsPoint(pointF, 0.5f));
    
    pointF = Point2F(11.0f, 5.0f);
    REQUIRE_FALSE(rectFloat.ContainsPoint(pointF, 0.5f));
    
    Rect2I rectNeg({ 10, 10 }, { -10, -10 });
    point = Point2I(-1, 5);
    REQUIRE(rectNeg.ContainsPoint(point, 2));
    
    point = Point2I(-3, 5);
    REQUIRE_FALSE(rectNeg.ContainsPoint(point, 2));
}

TEST_CASE("Geometry ContainsPoint 3D tests", "[math][geometry]")
{
    using namespace Kmpleete::Math;

    Rect3I rectInt({ 0, 0, 0 }, { 10, 10, 10 });
    Point3I point(5, 5, 5);
    REQUIRE(rectInt.ContainsPoint(point));

    point = Point3I(10, 10, 10);
    REQUIRE(rectInt.ContainsPoint(point));

    point = Point3I(5, 11, 5);
    REQUIRE_FALSE(rectInt.ContainsPoint(point));

    point = Point3I(-10, 5, 1);
    REQUIRE_FALSE(rectInt.ContainsPoint(point));

    rectInt = Rect3I({ 10, 10, 10 }, { 10, 10, 10 });
    point = Point3I(5, 5, 15);
    REQUIRE_FALSE(rectInt.ContainsPoint(point));

    point = Point3I(20, 10, 20);
    REQUIRE(rectInt.ContainsPoint(point));

    point = Point3I(100, 100, 10);
    REQUIRE_FALSE(rectInt.ContainsPoint(point));

    point = Point3I(-15, -15, -15);
    REQUIRE_FALSE(rectInt.ContainsPoint(point));

    rectInt = Rect3I({ 10, 10, 10 }, { -20, -20, -20 });
    point = Point3I(0, 0, 0);
    REQUIRE(rectInt.ContainsPoint(point));

    point = Point3I(-10, 10, 5);
    REQUIRE(rectInt.ContainsPoint(point));

    point = Point3I(-10, 11, -10);
    REQUIRE_FALSE(rectInt.ContainsPoint(point));

    rectInt = Rect3I({ 0, 0, 4 }, { 0, 0, 4 });
    point = Point3I(0, 0, 4);
    REQUIRE(rectInt.ContainsPoint(point));

    point = Point3I(1, 0, 4);
    REQUIRE_FALSE(rectInt.ContainsPoint(point));

    point = Point3I(0, -1, 0);
    REQUIRE_FALSE(rectInt.ContainsPoint(point));


    Rect3F rectFloat({ 0.0f, 0.0f, 0.0f }, { 10.0f, 10.0f, 10.0f });
    Point3F pointF(5.0f, 5.0f, 5.0f);
    REQUIRE(rectFloat.ContainsPoint(pointF));

    pointF = Point3F(10.0f, 10.0f, 10.0f);
    REQUIRE(rectFloat.ContainsPoint(pointF));

    pointF = Point3F(5.0f, 6.0f, 11.0f);
    REQUIRE_FALSE(rectFloat.ContainsPoint(pointF));

    pointF = Point3F(-10.0f, 5.0f, 5.0f);
    REQUIRE_FALSE(rectFloat.ContainsPoint(pointF));

    rectFloat = Rect3F({ 10.0f, 10.0f, 10.0f }, { 10.0f, 10.0f, 1.0f });
    pointF = Point3F(5.0f, 5.0f, 5.0f);
    REQUIRE_FALSE(rectFloat.ContainsPoint(pointF));

    pointF = Point3F(20.0f, 10.0f, 10.0f);
    REQUIRE(rectFloat.ContainsPoint(pointF));

    pointF = Point3F(100.0f, 100.0f, 0.0f);
    REQUIRE_FALSE(rectFloat.ContainsPoint(pointF));

    pointF = Point3F(-15.0f, -15.0f, 0.0f);
    REQUIRE_FALSE(rectFloat.ContainsPoint(pointF));

    rectFloat = Rect3F({ 10.0f, 10.0f, 10.0f }, { -20.0f, -20.0f, -20.0f });
    pointF = Point3F(0.0f, 0.0f, 0.0f);
    REQUIRE(rectFloat.ContainsPoint(pointF));

    pointF = Point3F(-10.0f, 10.0f, -10.0f);
    REQUIRE(rectFloat.ContainsPoint(pointF));

    pointF = Point3F(-10.0f, 0.0f, 100.0f);
    REQUIRE_FALSE(rectFloat.ContainsPoint(pointF));

    rectFloat = Rect3F({ 0.0f, 0.0f, 5.0f }, { 0.0f, 0.0f, 5.0f });
    pointF = Point3F(0.0f, 0.0f, 5.0f);
    REQUIRE(rectFloat.ContainsPoint(pointF));

    pointF = Point3F(1.0f, 0.0f, 5.0f);
    REQUIRE_FALSE(rectFloat.ContainsPoint(pointF));

    pointF = Point3F(0.0f, -1.0f, 5.0f);
    REQUIRE_FALSE(rectFloat.ContainsPoint(pointF));
}

TEST_CASE("Geometry ContainsPoint 3D with offset tests", "[math][geometry]")
{
    using namespace Kmpleete::Math;

    Rect3I rectInt({ 0, 0, 0 }, { 10, 10, 10 });
    Point3I point(11, 5, 5);
    REQUIRE(rectInt.ContainsPoint(point, 1));
    
    point = Point3I(12, 5, 5);
    REQUIRE_FALSE(rectInt.ContainsPoint(point, 1));
    
    point = Point3I(9, 5, 5);
    REQUIRE(rectInt.ContainsPoint(point, -1));
    
    point = Point3I(1, 5, 5);
    REQUIRE(rectInt.ContainsPoint(point, -1));
    
    point = Point3I(10, 10, 10);
    REQUIRE(rectInt.ContainsPoint(point, 0));
    
    point = Point3I(11, 10, 10);
    REQUIRE_FALSE(rectInt.ContainsPoint(point, 0));
    

    Rect3F rectFloat({ 0.0f, 0.0f, 0.0f }, { 10.0f, 10.0f, 10.0f });
    Point3F pointF(10.5f, 5.0f, 5.0f);
    REQUIRE(rectFloat.ContainsPoint(pointF, 0.5f));
    
    pointF = Point3F(11.0f, 5.0f, 5.0f);
    REQUIRE_FALSE(rectFloat.ContainsPoint(pointF, 0.5f));
    
    pointF = Point3F(5.0f, 10.5f, 5.0f);
    REQUIRE(rectFloat.ContainsPoint(pointF, 0.5f));
    
    pointF = Point3F(5.0f, 5.0f, 10.5f);
    REQUIRE(rectFloat.ContainsPoint(pointF, 0.5f));
}
//--------------------------------------------------------------------------


TEST_CASE("Geometry MapPoint 2D tests", "[math][geometry]")
{
    using namespace Kmpleete::Math;

    // Identity mapping: source and destination ranges are equal, the point does not change
    {
        Point2F point(3.0f, 4.0f);
        MapPoint(point, { 0.0f, 0.0f }, { 10.0f, 10.0f }, { 0.0f, 0.0f }, { 10.0f, 10.0f });
        REQUIRE((point.x == 3.0f && point.y == 4.0f));
    }

    // Scaling up: [0, 10] -> [0, 100]
    {
        Point2F point(5.0f, 5.0f);
        MapPoint(point, { 0.0f, 0.0f }, { 10.0f, 10.0f }, { 0.0f, 0.0f }, { 100.0f, 100.0f });
        REQUIRE((point.x == 50.0f && point.y == 50.0f));
    }

    // Scaling down: [0, 10] -> [0, 1]
    {
        Point2F point(5.0f, 5.0f);
        MapPoint(point, { 0.0f, 0.0f }, { 10.0f, 10.0f }, { 0.0f, 0.0f }, { 1.0f, 1.0f });
        REQUIRE((point.x == 0.5f && point.y == 0.5f));
    }

    // Different source and destination origins: [0, 10] -> [20, 40]
    {
        Point2F point(5.0f, 5.0f);
        MapPoint(point, { 0.0f, 0.0f }, { 10.0f, 10.0f }, { 20.0f, 20.0f }, { 40.0f, 40.0f });
        REQUIRE((point.x == 30.0f && point.y == 30.0f));
    }

    // Endpoints map exactly to the destination range boundaries
    {
        Point2F point(0.0f, 10.0f);
        MapPoint(point, { 0.0f, 0.0f }, { 10.0f, 10.0f }, { 20.0f, 20.0f }, { 40.0f, 40.0f });
        REQUIRE((point.x == 20.0f && point.y == 40.0f));
    }

    // Negative source range: [-10, 10] -> [0, 100]
    {
        Point2F point(0.0f, 0.0f);
        MapPoint(point, { -10.0f, -10.0f }, { 10.0f, 10.0f }, { 0.0f, 0.0f }, { 100.0f, 100.0f });
        REQUIRE((point.x == 50.0f && point.y == 50.0f));
    }

    // Reversed source range: [10, 0] -> [0, 100]
    {
        Point2F point(5.0f, 5.0f);
        MapPoint(point, { 10.0f, 10.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 100.0f, 100.0f });
        REQUIRE((point.x == 50.0f && point.y == 50.0f));
    }

    // Inverted destination range: [0, 10] -> [100, 0]
    {
        Point2F point(5.0f, 5.0f);
        MapPoint(point, { 0.0f, 0.0f }, { 10.0f, 10.0f }, { 100.0f, 100.0f }, { 0.0f, 0.0f });
        REQUIRE((point.x == 50.0f && point.y == 50.0f));

        point = Point2F(0.0f, 0.0f);
        MapPoint(point, { 0.0f, 0.0f }, { 10.0f, 10.0f }, { 100.0f, 100.0f }, { 0.0f, 0.0f });
        REQUIRE((point.x == 100.0f && point.y == 100.0f));

        point = Point2F(10.0f, 10.0f);
        MapPoint(point, { 0.0f, 0.0f }, { 10.0f, 10.0f }, { 100.0f, 100.0f }, { 0.0f, 0.0f });
        REQUIRE((point.x == 0.0f && point.y == 0.0f));
    }

    // Axes are mapped independently
    {
        Point2F point(5.0f, 5.0f);
        MapPoint(point, { 0.0f, 0.0f }, { 10.0f, 100.0f }, { 0.0f, 0.0f }, { 100.0f, 1000.0f });
        REQUIRE((point.x == 50.0f && point.y == 50.0f));
    }
}
//--------------------------------------------------------------------------


TEST_CASE("Geometry MapPoint 2D degenerate range tests", "[math][geometry]")
{
    using namespace Kmpleete::Math;

    // Degenerate source range on both axes: the point is returned unchanged
    {
        Point2F point(3.0f, 7.0f);
        MapPoint(point, { 5.0f, 5.0f }, { 5.0f, 5.0f }, { 0.0f, 0.0f }, { 100.0f, 100.0f });
        REQUIRE((point.x == 3.0f && point.y == 7.0f));
    }

    // Degenerate source range on a single axis only
    {
        Point2F point(5.0f, 7.0f);
        MapPoint(point, { 0.0f, 5.0f }, { 10.0f, 5.0f }, { 0.0f, 0.0f }, { 100.0f, 100.0f });
        REQUIRE((point.x == 50.0f && point.y == 7.0f));
    }
}
//--------------------------------------------------------------------------


TEST_CASE("Geometry MapPoint 2D clamp tests", "[math][geometry]")
{
    using namespace Kmpleete::Math;

    // Values outside the source range are not clamped by default
    {
        Point2F point(15.0f, -5.0f);
        MapPoint(point, { 0.0f, 0.0f }, { 10.0f, 10.0f }, { 0.0f, 0.0f }, { 100.0f, 100.0f });
        REQUIRE((point.x == 150.0f && point.y == -50.0f));
    }

    // With clamping enabled, out-of-range results are clamped to the destination range
    {
        Point2F point(15.0f, -5.0f);
        MapPoint(point, { 0.0f, 0.0f }, { 10.0f, 10.0f }, { 0.0f, 0.0f }, { 100.0f, 100.0f }, true);
        REQUIRE((point.x == 100.0f && point.y == 0.0f));
    }

    // In-range values are unaffected by clamping
    {
        Point2F point(5.0f, 5.0f);
        MapPoint(point, { 0.0f, 0.0f }, { 10.0f, 10.0f }, { 0.0f, 0.0f }, { 100.0f, 100.0f }, true);
        REQUIRE((point.x == 50.0f && point.y == 50.0f));
    }

    // Clamping works for a negative destination range
    {
        Point2F point(15.0f, -5.0f);
        MapPoint(point, { 0.0f, 0.0f }, { 10.0f, 10.0f }, { -100.0f, -100.0f }, { 0.0f, 0.0f }, true);
        REQUIRE((point.x == 0.0f && point.y == -100.0f));
    }
}
//--------------------------------------------------------------------------


TEST_CASE("Geometry MappedPoint 2D tests", "[math][geometry]")
{
    using namespace Kmpleete::Math;

    // MappedPoint returns a new point and leaves the source untouched
    {
        const Point2F point(5.0f, 5.0f);
        const Point2F mapped = MappedPoint(point, { 0.0f, 0.0f }, { 10.0f, 10.0f }, { 0.0f, 0.0f }, { 100.0f, 100.0f });
        REQUIRE((mapped.x == 50.0f && mapped.y == 50.0f));
        REQUIRE((point.x == 5.0f && point.y == 5.0f));
    }

    // MappedPoint result matches MapPoint for the same arguments
    {
        const Point2F point(15.0f, -5.0f);
        const Point2F mapped = MappedPoint(point, { 0.0f, 0.0f }, { 10.0f, 10.0f }, { 0.0f, 0.0f }, { 100.0f, 100.0f }, true);

        Point2F expected(15.0f, -5.0f);
        MapPoint(expected, { 0.0f, 0.0f }, { 10.0f, 10.0f }, { 0.0f, 0.0f }, { 100.0f, 100.0f }, true);

        REQUIRE(mapped == expected);
    }
}
//--------------------------------------------------------------------------