#include <gtest/gtest.h>
#include "geometry/kernel/point.h"

TEST(PointTest, Constructor)
{
    Point p(1, -2, 0);

    EXPECT_DOUBLE_EQ(p.getX(), 1);
    EXPECT_DOUBLE_EQ(p.getY(), -2);
    EXPECT_DOUBLE_EQ(p.getZ(), 0);
}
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
TEST(PointTest, SetData)
{
    Point p1(1, 2, 3);
    Point p2(4, 5, 6);

    p1.setData(p2);

    EXPECT_EQ(p1, p2);
}

TEST(PointTest, DotProduct)
{
    Point p1(1, 2, 3);
    Point p2(4, 5, 6);

    EXPECT_DOUBLE_EQ(p1.dot(p2), 32);
}

TEST(PointTest, CrossProduct)
{
    Point p1(1, 2, 3);
    Point p2(4, 5, 6);

    EXPECT_EQ(p1.cross(p2), Point(-3, 6, -3));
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

TEST(PointTest, EqualityAndNotEqualityOperator)
{
    Point p1(1, 2, 3);
    Point p2(1, 2, 3);
    Point p3(4, 5, 6);

    EXPECT_TRUE(p1 == p2);
    EXPECT_FALSE(p1 == p3);

    EXPECT_FALSE(p1 != p2);
    EXPECT_TRUE(p1 != p3);
}

TEST(PointTest, SubtractionOperator)
{
    Point p1(1, 2, 3);
    Point p2(4, 5, 6);

    EXPECT_EQ(p1 - p2, Point(-3, -3, -3));
}

TEST(PointTest, MultiplicationOperator)
{
    Point p(1, 2, 3);

    EXPECT_EQ(p * 2, Point(2, 4, 6));
    EXPECT_EQ(p * 0, Point(0, 0, 0));
    EXPECT_EQ(p * -2, Point(-2, -4, -6));
}

TEST(PointTest, AddOperator)
{
    Point p1(1, 2, 3);
    Point p2(4, 5, 6);

    EXPECT_EQ(p1 + p2, Point(5, 7, 9));
}