#include <gtest/gtest.h>
#include "geometry/kernel/point.h"

TEST(PointTest, ConstructorandGetters)
{
    Point p(1, 2, 3);
    EXPECT_DOUBLE_EQ(p.getX(), 1);
    EXPECT_DOUBLE_EQ(p.getY(), 2);
    EXPECT_DOUBLE_EQ(p.getZ(), 3);
}

TEST(PointTest, Setters)
{
    Point p(0, 0, 0);
    p.setX(4);
    p.setY(5);
    p.setZ(6);
    EXPECT_DOUBLE_EQ(p.getX(), 4);
    EXPECT_DOUBLE_EQ(p.getY(), 5);
    EXPECT_DOUBLE_EQ(p.getZ(), 6);
}

TEST(PointTest, AssignmentOperator)
{
    Point p1(1, 2, 3);
    Point p2(4, 5, 6);
    p2 = p1;
    EXPECT_DOUBLE_EQ(p2.getX(), 1);
    EXPECT_DOUBLE_EQ(p2.getY(), 2);
    EXPECT_DOUBLE_EQ(p2.getZ(), 3);
}

TEST(PointTest, EqualityOperator)
{
    Point p1(1, 2, 3);
    Point p2(1, 2, 3);
    Point p3(4, 5, 6);

    EXPECT_TRUE(p1 == p2);
    EXPECT_FALSE(p1 == p3);
}

TEST(PointTest, NotEqualityOperator)
{
    Point p1(1.5, 2.6, 3.7);
    Point p2(1.5, 2.6, 3.7);
    Point p3(4, 5, 6);

    EXPECT_FALSE(p1 != p2);
    EXPECT_TRUE(p1 != p3);
}


TEST(PointTest, GreaterThanAndLessThan)
{
    Point p1(-5, -5, -4);
    Point p2(0, 0, 0);

    EXPECT_TRUE(p2 > p1);
    EXPECT_TRUE(p1 < p2);
}

TEST(PointTest, PlusAndMiusOperators)
{
    Point p1(-1, -1, -1);
    double x =1;

    Point p3(0, 0, 0);
    Point p4(-2, -2, -2);

    EXPECT_TRUE(p1 + x == p3);
    EXPECT_TRUE(p1 - x == p4);
}

