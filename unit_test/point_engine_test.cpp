#include <gtest/gtest.h>
#include <memory>

#include "geometry/kernel/plane.h"
#include "geometry/kernel/point.h"
#include "geometry/engine/point_engine.h"
#include "geometry/safe_object.h"
#include "exception/geometry_exception.h"

TEST(PointEngineTest, CreatePoint)
{
    SafeObject safeObject;

    auto plane = std::make_unique<Plane3D>(Point(0, 0, 0), Point(1, 0, 0), Point(0, 1, 0), Point(0, 0, 1), 20);

    int planeId = safeObject.addPlane(std::move(plane));
    safeObject.setActivePlane(planeId);

    Parser::PointData data{0, 2, 3, 0};

    PointEngine::create(safeObject, data);
    Point* point = safeObject.getPoint(data.id);

    ASSERT_NE(point, nullptr);
    EXPECT_EQ(*point, Point(2, 3, 0));
    EXPECT_EQ(safeObject.getPlaneIdPoints(data.id), planeId);
}
TEST(PointEngineTest, CreateWithoutActivePlane)
{
    SafeObject safeObject;
    Parser::PointData data{0, 2, 3, 0};

    EXPECT_THROW(PointEngine::create(safeObject, data), GeometryException);
}
TEST(PointEngineTest, CreatePointOutsidePlane)
{
    SafeObject safeObject;

    auto plane = std::make_unique<Plane3D>(Point(0, 0, 0), Point(1, 0, 0), Point(0, 1, 0), Point(0, 0, 1), 20);

    int planeId = safeObject.addPlane(std::move(plane));
    safeObject.setActivePlane(planeId);

    Parser::PointData data{0, 2, 3, 5};
    EXPECT_THROW(PointEngine::create(safeObject, data), GeometryException);
}
TEST(PointEngineTest, UpdatePoint)
{
    SafeObject safeObject;

    auto plane = std::make_unique<Plane3D>(Point(0, 0, 0), Point(1, 0, 0), Point(0, 1, 0), Point(0, 0, 1), 20);

    int planeId = safeObject.addPlane(std::move(plane));
    safeObject.setActivePlane(planeId);

    Parser::PointData data{0, 2, 3, 0};
    PointEngine::create(safeObject, data);

    data.x = 5;
    data.y = 6;

    PointEngine::update(safeObject, data);
    Point* point = safeObject.getPoint(data.id);

    ASSERT_NE(point, nullptr);
    EXPECT_EQ(*point, Point(5, 6, 0));
}
TEST(PointEngineTest, UpdateInvalidPoint)
{
    SafeObject safeObject;
    Parser::PointData data{999, 2, 3, 0};

    EXPECT_THROW(PointEngine::update(safeObject, data), GeometryException);
}
TEST(PointEngineTest, IsPointOnPlane)
{
    SafeObject safeObject;

    auto plane = std::make_unique<Plane3D>(Point(0, 0, 0), Point(1, 0, 0), Point(0, 1, 0), Point(0, 0, 1), 20);
    int planeId = safeObject.addPlane(std::move(plane));

    EXPECT_TRUE(PointEngine::isPointOnPlane(safeObject, planeId, 2, 3, 0));
    EXPECT_TRUE(PointEngine::isPointOnPlane(safeObject, planeId, 10, 10, 0));
    EXPECT_FALSE(PointEngine::isPointOnPlane(safeObject, planeId, 11, 3, 0));
    EXPECT_FALSE(PointEngine::isPointOnPlane(safeObject, planeId, 2, 3, 5));
}