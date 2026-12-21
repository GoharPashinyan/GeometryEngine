#include <gtest/gtest.h>
#include <memory>
#include <utility>

#include "geometry/kernel/plane.h"
#include "geometry/kernel/line.h"
#include "geometry/engine/line_engine.h"
#include "geometry/safe_object.h"
#include "exception/geometry_exception.h"

TEST(LineEngineTest, CreateLine)
{
    SafeObject safeObject;

    auto plane = std::make_unique<Plane3D>(Point(0, 0, 0), Point(1, 0, 0), Point(0, 1, 0), Point(0, 0, 1), 20);

    int planeId = safeObject.addPlane(std::move(plane));
    safeObject.setActivePlane(planeId);

    Parser::LineData data{0, Point(0, 0, 0), Point(3, 4, 0)};
    LineEngine::create(safeObject, data);
    Line* line = safeObject.getLine(data.id);

    ASSERT_NE(line, nullptr);

    EXPECT_EQ(line->getData().p1, Point(0, 0, 0));
    EXPECT_EQ(line->getData().p2, Point(3, 4, 0));
    EXPECT_DOUBLE_EQ(line->Length(), 5);
    EXPECT_EQ(safeObject.getPlaneIdLines(data.id), planeId);
}
TEST(LineEngineTest, CreateWithoutActivePlane)
{
    SafeObject safeObject;
    Parser::LineData data{0, Point(0, 0, 0), Point(3, 4, 0)};

    EXPECT_THROW(LineEngine::create(safeObject, data), GeometryException);
}
TEST(LineEngineTest, CreateLineWithSamePoints)
{
    SafeObject safeObject;

    auto plane = std::make_unique<Plane3D>(Point(0, 0, 0), Point(1, 0, 0), Point(0, 1, 0), Point(0, 0, 1), 20);
    int planeId = safeObject.addPlane(std::move(plane));
    safeObject.setActivePlane(planeId);

    Parser::LineData data{0, Point(2, 3, 0), Point(2, 3, 0)};

    EXPECT_THROW(LineEngine::create(safeObject, data), GeometryException);
}
TEST(LineEngineTest, CreateLineOutsidePlane)
{
    SafeObject safeObject;

    auto plane = std::make_unique<Plane3D>(Point(0, 0, 0), Point(1, 0, 0), Point(0, 1, 0), Point(0, 0, 1), 20);
    int planeId = safeObject.addPlane(std::move(plane));
    safeObject.setActivePlane(planeId);

    Parser::LineData data{0, Point(0, 0, 0), Point(3, 4, 5)};

    EXPECT_THROW(LineEngine::create(safeObject, data), GeometryException);
}

TEST(LineEngineTest, UpdateLine)
{
    SafeObject safeObject;

    auto plane = std::make_unique<Plane3D>(Point(0, 0, 0), Point(1, 0, 0), Point(0, 1, 0), Point(0, 0, 1), 20);
    int planeId = safeObject.addPlane(std::move(plane));
    safeObject.setActivePlane(planeId);

    Parser::LineData data{0, Point(0, 0, 0), Point(3, 4, 0)};
    LineEngine::create(safeObject, data);

    data.p1 = Point(1, 1, 0);
    data.p2 = Point(7, 9, 0);

    LineEngine::update(safeObject, data);
    Line* line = safeObject.getLine(data.id);

    ASSERT_NE(line, nullptr);

    EXPECT_EQ(line->getData().p1, Point(1, 1, 0));
    EXPECT_EQ(line->getData().p2, Point(7, 9, 0));
    EXPECT_DOUBLE_EQ(line->Length(), 10);
}
TEST(LineEngineTest, UpdateInvalidLine)
{
    SafeObject safeObject;
    Parser::LineData data{999, Point(0, 0, 0), Point(3, 4, 0)};

    EXPECT_THROW(LineEngine::update(safeObject, data), GeometryException);
}
TEST(LineEngineTest, IsLineOnPlane)
{
    SafeObject safeObject;

    auto plane = std::make_unique<Plane3D>(Point(0, 0, 0), Point(1, 0, 0), Point(0, 1, 0), Point(0, 0, 1), 20);
    int planeId = safeObject.addPlane(std::move(plane));

    EXPECT_TRUE(LineEngine::isLineOnPlane(safeObject, planeId, Point(0, 0, 0), Point(3, 4, 0)));
    EXPECT_TRUE(LineEngine::isLineOnPlane(safeObject, planeId, Point(-10, -10, 0), Point(10, 10, 0)));
    EXPECT_FALSE(LineEngine::isLineOnPlane(safeObject, planeId, Point(0, 0, 0), Point(11, 4, 0)));
    EXPECT_FALSE(LineEngine::isLineOnPlane(safeObject, planeId, Point(0, 0, 0), Point(3, 4, 5)));
    EXPECT_FALSE(LineEngine::isLineOnPlane(safeObject, 999, Point(0, 0, 0), Point(3, 4, 0)));
}