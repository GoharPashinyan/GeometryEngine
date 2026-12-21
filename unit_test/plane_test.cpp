#include <gtest/gtest.h>

#include "geometry/kernel/plane.h"
#include "geometry/kernel/point.h"
#include "exception/geometry_exception.h"

TEST(PlaneTest, Constructor)
{
    Plane3D plane(
        Point(0, 3, 2),
        Point(0, 1, 0),
        Point(0, 0, 1),
        Point(1, 0, 0),
        20
    );

    EXPECT_EQ(plane.getPosition(), Point(0, 3, 2));
    EXPECT_EQ(plane.getXDirection(), Point(0, 1, 0));
    EXPECT_EQ(plane.getYDirection(), Point(0, 0, 1));
    EXPECT_EQ(plane.getZDirection(), Point(1, 0, 0));
    EXPECT_DOUBLE_EQ(plane.getLength(), 20);
}
TEST(PlaneTest, GetData)
{
    Plane3D plane(
        Point(0, 3, 2),
        Point(0, 1, 0),
        Point(0, 0, 1),
        Point(1, 0, 0),
        20
    );

    auto data = plane.getData();

    EXPECT_EQ(data.id, 0);
    EXPECT_EQ(data.position, Point(0, 3, 2));
    EXPECT_EQ(data.x, Point(0, 1, 0));
    EXPECT_EQ(data.y, Point(0, 0, 1));
    EXPECT_EQ(data.z, Point(1, 0, 0));
    EXPECT_DOUBLE_EQ(data.length, 20);
}
TEST(PlaneTest, MaximumLength)
{
    EXPECT_NO_THROW(Plane3D(Point(0, 0, 0), Point(1, 0, 0), Point(0, 1, 0), Point(0, 0, 1), 2000));
}
TEST(PlaneTest, LengthOutsideRange)
{
    EXPECT_THROW(Plane3D(Point(0, 0, 0), Point(1, 0, 0), Point(0, 1, 0), Point(0, 0, 1), 2001), GeometryException);
    EXPECT_THROW(Plane3D(Point(0, 0, 0), Point(1, 0, 0), Point(0, 1, 0), Point(0, 0, 1), 9), GeometryException);
}
