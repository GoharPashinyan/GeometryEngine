#include <gtest/gtest.h>

#include "geometry/kernel/circle.h"
#include "geometry/kernel/point.h"
#include "exception/geometry_exception.h"

TEST(CircleTest, Constructor)
{
    Circle circle(Point(0, 11, 2), 4, Point(1, 0, 0));
    auto data = circle.getData();

    EXPECT_EQ(data.center, Point(0, 11, 2));
    EXPECT_EQ(data.radius, 4);
    EXPECT_EQ(data.normal, Point(1, 0, 0));
   // EXPECT_THROW(Circle(Point(0, 11, 2), 4, Point(1, 0, 0)), GeometryException);
}
TEST(CircleTest, SetData)
{
    Circle circle(Point(2, 5, 4), 4, Point(1, 0, 0));

    Point center(0, 0, 0);
    double radius = 6;
    Point normal(0, 0, 1);

    circle.setData(center, radius, normal);

    auto data = circle.getData();

    EXPECT_EQ(data.center, center);
    EXPECT_NEAR(data.radius, radius, 1e-9);
    EXPECT_EQ(data.normal, normal);
}