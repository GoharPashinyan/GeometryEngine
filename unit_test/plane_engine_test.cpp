#include <gtest/gtest.h>

#include "geometry/engine/plane_engine.h"
#include "geometry/kernel/plane.h"
#include "geometry/safe_object.h"
#include "exception/geometry_exception.h"
#include "parser/parser.h"

TEST(PlaneEngineTest, CreatePlane)
{
    SafeObject safeObject;
    Parser::PlaneData data{
        0,
        Point(0, 0, 0),
        Point(1, 0, 0),
        Point(0, 1, 0),
        Point(0, 0, 1),
        20
    };

    PlaneEngine::create(safeObject, data);
    Plane3D* plane = safeObject.getPlane(data.id);

    ASSERT_NE(plane, nullptr);
    EXPECT_EQ(plane->getPosition(), Point(0, 0, 0));
    EXPECT_DOUBLE_EQ(plane->getLength(), 20);
    EXPECT_TRUE(safeObject.isActivePlane());
    EXPECT_EQ(safeObject.getActivePlaneId(), data.id);
}
TEST(PlaneEngineTest, CreatePlaneWhenAnotherIsActive)
{
    SafeObject safeObject;
    Parser::PlaneData data{
        0,
        Point(0, 0, 0),
        Point(1, 0, 0),
        Point(0, 1, 0),
        Point(0, 0, 1),
        20
    };

    PlaneEngine::create(safeObject, data);
    EXPECT_THROW(PlaneEngine::create(safeObject, data), GeometryException);
}
TEST(PlaneEngineTest, CreateInvalidPlane)
{
    SafeObject safeObject;
    Parser::PlaneData data{
        0,
        Point(0, 0, 5),
        Point(1, 0, 0),
        Point(0, 1, 0),
        Point(0, 0, 1),
        20
    };

    EXPECT_THROW(PlaneEngine::create(safeObject, data), GeometryException);
    EXPECT_FALSE(safeObject.isActivePlane());
}
TEST(PlaneEngineTest, ActivatePlane)
{
    SafeObject safeObject;
    Parser::PlaneData data{
        0,
        Point(0, 0, 0),
        Point(1, 0, 0),
        Point(0, 1, 0),
        Point(0, 0, 1),
        20
    };

    PlaneEngine::create(safeObject, data);
    safeObject.deactivatePlane();
    PlaneEngine::activate(safeObject, data);

    EXPECT_TRUE(safeObject.isActivePlane());
    EXPECT_EQ(safeObject.getActivePlaneId(), data.id);
}
TEST(PlaneEngineTest, ActivateInvalidPlane)
{
    SafeObject safeObject;
    Parser::PlaneData data{
        999,
        Point(0, 0, 0),
        Point(1, 0, 0),
        Point(0, 1, 0),
        Point(0, 0, 1),
        20
    };
    EXPECT_THROW(PlaneEngine::activate(safeObject, data), GeometryException);
}
TEST(PlaneEngineTest, DeactivatePlane)
{
    SafeObject safeObject;
    Parser::PlaneData data{
        0,
        Point(0, 0, 0),
        Point(1, 0, 0),
        Point(0, 1, 0),
        Point(0, 0, 1),
        20
    };
    PlaneEngine::create(safeObject, data);
    PlaneEngine::deactivate(safeObject, data);

    EXPECT_FALSE(safeObject.isActivePlane());
    EXPECT_NE(safeObject.getPlane(data.id), nullptr);
}
TEST(PlaneEngineTest, DeactivateInActivePlane)
{
    SafeObject safeObject;
    Parser::PlaneData data{
        0,
        Point(0, 0, 0),
        Point(1, 0, 0),
        Point(0, 1, 0),
        Point(0, 0, 1),
        20
    };

    PlaneEngine::create(safeObject, data);
    PlaneEngine::deactivate(safeObject, data);

    EXPECT_THROW(PlaneEngine::deactivate(safeObject, data), GeometryException);
}

TEST(PlaneEngineTest, IsValidPlane)
{
    // Top
    EXPECT_TRUE(PlaneEngine::isValidPlane(
        Point(0, 0, 0),
        Point(1, 0, 0),
        Point(0, 1, 0),
        Point(0, 0, 1),
        20
    ));
    // Bottom
    EXPECT_TRUE(PlaneEngine::isValidPlane(
        Point(0, 0, 0),
        Point(1, 0, 0),
        Point(0, -1, 0),
        Point(0, 0, -1),
        20
    ));
    // Front
    EXPECT_TRUE(PlaneEngine::isValidPlane(
        Point(0, 0, 0),
        Point(1, 0, 0),
        Point(0, 0, -1),
        Point(0, 1, 0),
        20
    ));
    // Back
    EXPECT_TRUE(PlaneEngine::isValidPlane(
        Point(0, 0, 0),
        Point(1, 0, 0),
        Point(0, 0, 1),
        Point(0, -1, 0),
        20
    ));
    // Right
    EXPECT_TRUE(PlaneEngine::isValidPlane(
        Point(0, 0, 0),
        Point(0, 1, 0),
        Point(0, 0, 1),
        Point(1, 0, 0),
        20
    ));
    // Left
    EXPECT_TRUE(PlaneEngine::isValidPlane(
        Point(0, 0, 0),
        Point(0, 1, 0),
        Point(0, 0, -1),
        Point(-1, 0, 0),
        20
    ));
    // Invalid length
    EXPECT_FALSE(PlaneEngine::isValidPlane(
        Point(0, 0, 0),
        Point(1, 0, 0),
        Point(0, 1, 0),
        Point(0, 0, 1),
        -10
    ));
    // Invalid position
    EXPECT_FALSE(PlaneEngine::isValidPlane(
        Point(0, 0, 5),
        Point(1, 0, 0),
        Point(0, 1, 0),
        Point(0, 0, 1),
        20
    ));
    // Invalid direction
    EXPECT_FALSE(PlaneEngine::isValidPlane(
        Point(0, 0, 0),
        Point(1, 0, 0),
        Point(0, 1, 0),
        Point(1, 0, 0),
        20
    ));
}