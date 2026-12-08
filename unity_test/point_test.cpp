#include <gtest/gtest.h>
#include "Geometry/point.h"

TEST(PointTest, ConstructorandGetters)
{
    Point p(1.0, 2.0, 3.0);
    EXPECT_DOUBLE_EQ(p.getX(), 1.0);
    EXPECT_DOUBLE_EQ(p.getY(), 2.0);
    EXPECT_DOUBLE_EQ(p.getZ(), 3.0);
}

TEST(PointTest, Setters)
{
    Point p(0.0, 0.0, 0.0);
    p.setX(4.0);
    p.setY(5.0);
    p.setZ(6.0);
    EXPECT_DOUBLE_EQ(p.getX(), 4.0);
    EXPECT_DOUBLE_EQ(p.getY(), 5.0);
    EXPECT_DOUBLE_EQ(p.getZ(), 6.0);
}

TEST(PointTest, AssignmentOperator)
{
    Point p1(1.0, 2.0, 3.0);
    Point p2(4.0, 5.0, 6.0);
    p2 = p1;
    EXPECT_DOUBLE_EQ(p2.getX(), 1.0);
    EXPECT_DOUBLE_EQ(p2.getY(), 2.0);
    EXPECT_DOUBLE_EQ(p2.getZ(), 3.0);
}

TEST(PointTest, DefaultConstructorDeleted)
{
    EXPECT_FALSE((std::is_default_constructible<Point>::value));
}

TEST(PointTest, EqualityOperator)
{
    Point p1(1.0, 2.0, 3.0);
    Point p2(1.0, 2.0, 3.0);
    Point p3(4.0, 5.0, 6.0);

    EXPECT_TRUE(p1 == p2);
    EXPECT_FALSE(p1 == p3);
}