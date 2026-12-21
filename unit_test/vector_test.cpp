#include <gtest/gtest.h>
#include "geometry/kernel/vector.h"

TEST(Vector3DTest, ConstructorandGetters)
{
    Vector3D v(1, 2, 3);
    EXPECT_DOUBLE_EQ(v.getX(), 1);
    EXPECT_DOUBLE_EQ(v.getY(), 2);
    EXPECT_DOUBLE_EQ(v.getZ(), 3);
}
TEST(Vector3DTest, Constructor)
{
    Vector3D v(1, -2, 0);

    EXPECT_DOUBLE_EQ(v.getX(), 1);
    EXPECT_DOUBLE_EQ(v.getY(), -2);
    EXPECT_DOUBLE_EQ(v.getZ(), 0);
}
TEST(Vector3DTest, Setters)
{
    Vector3D v(0, 0, 0);
    v.setX(4);
    v.setY(5);
    v.setZ(6);
    EXPECT_DOUBLE_EQ(v.getX(), 4);
    EXPECT_DOUBLE_EQ(v.getY(), 5);
    EXPECT_DOUBLE_EQ(v.getZ(), 6);
}
TEST(Vector3DTest, DotProduct)
{
    Vector3D v1(1, 2, 3);
    Vector3D v2(4, 5, 6);

    EXPECT_DOUBLE_EQ(v1.dot(v2), 32);
}
TEST(Vector3DTest, Cross)
{
    Vector3D v1(1, 1, 1);
    Vector3D v2(-1, -2, -3);

    EXPECT_EQ(v2.cross(v1), Vector3D(1, -2, 1));
    EXPECT_EQ(v1.cross(v2), Vector3D(-1, 2, -1));
}
TEST(Vector3DTest, AssignmentOperator)
{
    Vector3D v1(1, 2, 3);
    Vector3D v2(4, 5, 6);
    v2 = v1;
    EXPECT_DOUBLE_EQ(v2.getX(), 1);
    EXPECT_DOUBLE_EQ(v2.getY(), 2);
    EXPECT_DOUBLE_EQ(v2.getZ(), 3);
}
TEST(Vector3DTest, EqualityOperator)
{
    Vector3D v1(1, 2, 3);
    Vector3D v2(1, 2, 3);
    Vector3D v3(4, 5, 6);

    EXPECT_TRUE(v1 == v2);
    EXPECT_FALSE(v1 == v3);
}