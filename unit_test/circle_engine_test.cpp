#include <gtest/gtest.h>
#include <memory>
#include <utility>

#include "geometry/kernel/plane.h"
#include "geometry/kernel/point.h"
#include "geometry/kernel/circle.h"
#include "geometry/engine/circle_engine.h"
#include "geometry/safe_object.h"
#include "exception/geometry_exception.h"

TEST(CircleEngineTest, CreateCircle)
{
    SafeObject safeObject;
    auto plane = std::make_unique<Plane3D>(Point(0, 0, 0), Point(1, 0, 0), Point(0, 1, 0), Point(0, 0, 1), 20);
    int planeId = safeObject.addPlane(std::move(plane));
    safeObject.setActivePlane(planeId);

    Parser::CircleData data{0, Point(2, 3, 0), 4, Point(0, 0, 1)};
    CircleEngine::create(safeObject, data);
    Circle* circle = safeObject.getCircle(data.id);

    ASSERT_NE(circle, nullptr);

    auto circleData = circle->getData();

    EXPECT_EQ(circleData.center, Point(2, 3, 0));
    EXPECT_NEAR(circleData.radius, 4.0, 1e-9);
    EXPECT_EQ(circleData.normal, Point(0, 0, 1));
    EXPECT_EQ(safeObject.getPlaneIdCircles(data.id), planeId);
}
TEST(CircleEngineTest, CreateWithoutActivePlane)
{
    SafeObject safeObject;
    Parser::CircleData data{0, Point(2, 3, 0), 4, Point(0, 0, 1)};
    EXPECT_THROW(CircleEngine::create(safeObject, data), GeometryException);
}
TEST(CircleEngineTest, CreateWithInvalidRadius)
{
    SafeObject safeObject;

    auto plane = std::make_unique<Plane3D>(Point(0, 0, 0), Point(1, 0, 0), Point(0, 1, 0), Point(0, 0, 1), 20);
    int planeId = safeObject.addPlane(std::move(plane));
    safeObject.setActivePlane(planeId);

    Parser::CircleData data{0, Point(2, 3, 0), -4, Point(0, 0, 1)};
    EXPECT_THROW(CircleEngine::create(safeObject, data), GeometryException);

    data.radius = 0;
    EXPECT_THROW(CircleEngine::create(safeObject, data), GeometryException);
}
TEST(CircleEngineTest, CreateCircleOutsidePlane)
{
    SafeObject safeObject;

    auto plane = std::make_unique<Plane3D>(Point(0, 0, 0), Point(1, 0, 0), Point(0, 1, 0), Point(0, 0, 1), 20);

    int planeId = safeObject.addPlane(std::move(plane));
    safeObject.setActivePlane(planeId);

    Parser::CircleData data{0, Point(8, 0, 0), 4, Point(0, 0, 1)};
    EXPECT_THROW(CircleEngine::create(safeObject, data), GeometryException);
}
TEST(CircleEngineTest, CreateWithInvalidNormal)
{
    SafeObject safeObject;

    auto plane = std::make_unique<Plane3D>(
        Point(0, 0, 0), Point(1, 0, 0),
        Point(0, 1, 0), Point(0, 0, 1), 20);
    int planeId = safeObject.addPlane(std::move(plane));
    safeObject.setActivePlane(planeId);

    Parser::CircleData data{0, Point(2, 3, 0), 4, Point(0, 0, 0)};
    EXPECT_THROW(CircleEngine::create(safeObject, data), GeometryException);
}

TEST(CircleEngineTest, UpdateCircle)
{
    SafeObject safeObject;

    auto plane = std::make_unique<Plane3D>(
        Point(0, 0, 0), Point(1, 0, 0),
        Point(0, 1, 0), Point(0, 0, 1), 20);

    int planeId = safeObject.addPlane(std::move(plane));
    safeObject.setActivePlane(planeId);

    Parser::CircleData data{0, Point(2, 3, 0), 4, Point(0, 0, 1)};

    CircleEngine::create(safeObject, data);

    data.center = Point(1, 1, 0);
    data.radius = 6;
    data.normal = Point(0, 0, -1);

    CircleEngine::update(safeObject, data);

    Circle* circle = safeObject.getCircle(data.id);

    ASSERT_NE(circle, nullptr);

    auto circleData = circle->getData();

    EXPECT_EQ(circleData.center, Point(1, 1, 0));
    EXPECT_NEAR(circleData.radius, 6.0, 1e-9);
    EXPECT_EQ(circleData.normal, Point(0, 0, -1));
}

TEST(CircleEngineTest, UpdateInvalidCircle)
{
    SafeObject safeObject;

    auto plane = std::make_unique<Plane3D>(
        Point(0, 0, 0), Point(1, 0, 0),
        Point(0, 1, 0), Point(0, 0, 1), 20);

    int planeId = safeObject.addPlane(std::move(plane));
    safeObject.setActivePlane(planeId);

    Parser::CircleData data{999, Point(2, 3, 0), 4, Point(0, 0, 1)};

    EXPECT_THROW(CircleEngine::update(safeObject, data), GeometryException);
}

TEST(CircleEngineTest, IsCircleOnPlane)
{
    SafeObject safeObject;

    auto plane = std::make_unique<Plane3D>(
        Point(0, 0, 0), Point(1, 0, 0),
        Point(0, 1, 0), Point(0, 0, 1), 20);

    int planeId = safeObject.addPlane(std::move(plane));

    EXPECT_TRUE(CircleEngine::isCircleOnPlane(
        safeObject, planeId, Point(0, 0, 0), 4, Point(0, 0, 1)));

    EXPECT_TRUE(CircleEngine::isCircleOnPlane(
        safeObject, planeId, Point(0, 0, 0), 10, Point(0, 0, 1)));

    EXPECT_FALSE(CircleEngine::isCircleOnPlane(
        safeObject, planeId, Point(0, 0, 0), 11, Point(0, 0, 1)));

    EXPECT_FALSE(CircleEngine::isCircleOnPlane(
        safeObject, planeId, Point(0, 0, 5), 4, Point(0, 0, 1)));

    EXPECT_FALSE(CircleEngine::isCircleOnPlane(
        safeObject, planeId, Point(0, 0, 0), 4, Point(1, 0, 0)));
}