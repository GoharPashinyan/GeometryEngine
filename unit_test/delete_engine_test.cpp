#include <gtest/gtest.h>
#include <memory>

#include "geometry/engine/delete_engine.h"
#include "geometry/kernel/plane.h"
#include "geometry/kernel/point.h"
#include "geometry/kernel/line.h"
#include "geometry/kernel/circle.h"
#include "geometry/safe_object.h"
#include "exception/geometry_exception.h"
#include "parser/parser.h"

static int createPlane(SafeObject& safeObject)
{
    auto plane = std::make_unique<Plane3D>(
        Point(0, 0, 0),
        Point(1, 0, 0),
        Point(0, 1, 0),
        Point(0, 0, 1),
        20
    );
    return safeObject.addPlane(std::move(plane));
}
TEST(DeleteEngineTest, DeleteObjects)
{
    SafeObject safeObject;

    int planeId = createPlane(safeObject);
    safeObject.setActivePlane(planeId);

    int pointId = safeObject.addPoint(std::make_unique<Point>(2, 3, 0),planeId);
    int lineId = safeObject.addLine(std::make_unique<Line>(Point(1, 2, 0), Point(5, 2, 0)), planeId);
    int circleId = safeObject.addCircle(std::make_unique<Circle>(
            Point(0, 0, 0), 3, Point(0, 0, 1)),planeId);

    Parser::DeleteData data{{pointId, lineId, circleId}};

    EXPECT_NO_THROW(DeleteEngine::remove(safeObject, data));

    EXPECT_EQ(safeObject.getPoint(pointId), nullptr);
    EXPECT_EQ(safeObject.getLine(lineId), nullptr);
    EXPECT_EQ(safeObject.getCircle(circleId), nullptr);

    EXPECT_TRUE(safeObject.getPlanePointIds(planeId).empty());
    EXPECT_TRUE(safeObject.getPlaneLineIds(planeId).empty());
    EXPECT_TRUE(safeObject.getPlaneCircleIds(planeId).empty());

    EXPECT_NE(safeObject.getPlane(planeId), nullptr);
    EXPECT_TRUE(safeObject.isActivePlane());
    EXPECT_EQ(safeObject.getActivePlaneId(), planeId);
}
TEST(DeleteEngineTest, DeleteInactivePlane)
{
    SafeObject safeObject;

    int planeId = createPlane(safeObject);
    Parser::DeleteData data{{planeId}};

    EXPECT_NO_THROW(DeleteEngine::remove(safeObject, data));
    EXPECT_EQ(safeObject.getPlane(planeId), nullptr);
}
TEST(DeleteEngineTest, DeleteMultiplePlanes)
{
    SafeObject safeObject;

    int firstPlaneId = createPlane(safeObject);
    int secondPlaneId = createPlane(safeObject);
    Parser::DeleteData data{{firstPlaneId, secondPlaneId}};

    EXPECT_NO_THROW(DeleteEngine::remove(safeObject, data));
    EXPECT_EQ(safeObject.getPlane(firstPlaneId), nullptr);
    EXPECT_EQ(safeObject.getPlane(secondPlaneId), nullptr);
}
TEST(DeleteEngineTest, DeleteActivePlane)
{
    SafeObject safeObject;

    int planeId = createPlane(safeObject);
    safeObject.setActivePlane(planeId);
    Parser::DeleteData data{{planeId}};

    EXPECT_THROW(DeleteEngine::remove(safeObject, data),GeometryException);
    EXPECT_NE(safeObject.getPlane(planeId), nullptr);
    EXPECT_TRUE(safeObject.isActivePlane());
    EXPECT_EQ(safeObject.getActivePlaneId(), planeId);
}
TEST(DeleteEngineTest, DeleteInvalidObjectID)
{
    SafeObject safeObject;
    Parser::DeleteData data{{999}};

    EXPECT_THROW(DeleteEngine::remove(safeObject, data),GeometryException);
}
TEST(DeleteEngineTest, DeletePlanesAndObjectsTogether)
{
    SafeObject safeObject;
    int planeId = createPlane(safeObject);
    int pointId = safeObject.addPoint(std::make_unique<Point>(2, 3, 0), planeId);

    Parser::DeleteData data{{planeId, pointId}};

    EXPECT_THROW(DeleteEngine::remove(safeObject, data), GeometryException);
    EXPECT_NE(safeObject.getPlane(planeId), nullptr);
    EXPECT_NE(safeObject.getPoint(pointId), nullptr);
}
TEST(DeleteEngineTest, DeleteWithoutActivePlane)
{
    SafeObject safeObject;

    int planeId = createPlane(safeObject);
    int pointId = safeObject.addPoint(std::make_unique<Point>(2, 3, 0), planeId);
    Parser::DeleteData data{{pointId}};

    EXPECT_THROW(DeleteEngine::remove(safeObject, data), GeometryException);
    EXPECT_NE(safeObject.getPoint(pointId), nullptr);
}
TEST(DeleteEngineTest, DeleteObjectFromAnotherPlane)
{
    SafeObject safeObject;
    int firstPlaneId = createPlane(safeObject);
    int secondPlaneId = createPlane(safeObject);
    int pointId = safeObject.addPoint(std::make_unique<Point>(2, 3, 0), firstPlaneId);
    safeObject.setActivePlane(secondPlaneId);
    Parser::DeleteData data{{pointId}};

    EXPECT_THROW(DeleteEngine::remove(safeObject, data), GeometryException);
    EXPECT_NE(safeObject.getPoint(pointId), nullptr);
    EXPECT_EQ(safeObject.getPlaneIdPoints(pointId), firstPlaneId);
}
TEST(DeleteEngineTest, FailedDeletePreservesObjects)
{
    SafeObject safeObject;
    int planeId = createPlane(safeObject);
    safeObject.setActivePlane(planeId);
    int pointId = safeObject.addPoint(std::make_unique<Point>(2, 3, 0), planeId);
    int lineId = safeObject.addLine(std::make_unique<Line>(Point(1, 2, 0), Point(5, 2, 0)), planeId);

    Parser::DeleteData data{{pointId, 999, lineId}};

    EXPECT_THROW(DeleteEngine::remove(safeObject, data), GeometryException);
    EXPECT_NE(safeObject.getPoint(pointId), nullptr);
    EXPECT_NE(safeObject.getLine(lineId), nullptr);
    EXPECT_EQ(safeObject.getPlaneIdPoints(pointId), planeId);
    EXPECT_EQ(safeObject.getPlaneIdLines(lineId), planeId);
}
TEST(DeleteEngineTest, DeletePlaneWithObjects)
{
    SafeObject safeObject;

    int planeId = createPlane(safeObject);
    int pointId = safeObject.addPoint(std::make_unique<Point>(2, 3, 0), planeId);
    int lineId = safeObject.addLine(std::make_unique<Line>(Point(1, 2, 0), Point(5, 2, 0)),planeId);
    int circleId = safeObject.addCircle(std::make_unique<Circle>(
            Point(0, 0, 0), 3, Point(0, 0, 1)), planeId);
    Parser::DeleteData data{{planeId}};

    EXPECT_NO_THROW(DeleteEngine::remove(safeObject, data));
    EXPECT_EQ(safeObject.getPlane(planeId), nullptr);
    EXPECT_EQ(safeObject.getPoint(pointId), nullptr);
    EXPECT_EQ(safeObject.getLine(lineId), nullptr);
    EXPECT_EQ(safeObject.getCircle(circleId), nullptr);
}