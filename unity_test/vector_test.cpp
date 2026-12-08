#include <gtest/gtest.h>
#include "Geometry/vector.h"


TEST(Vector3DTest, ConstructorandGetters)
{
    Vector3D v(1.0, 2.0, 3.0);
    EXPECT_DOUBLE_EQ(v.getX(), 1.0);
    EXPECT_DOUBLE_EQ(v.getY(), 2.0);
    EXPECT_DOUBLE_EQ(v.getZ(), 3.0);
}

TEST(Vector3DTest, Setters)
{
    Vector3D v(0.0, 0.0, 0.0);
    v.setX(4.0);
    v.setY(5.0);
    v.setZ(6.0);
    EXPECT_DOUBLE_EQ(v.getX(), 4.0);
    EXPECT_DOUBLE_EQ(v.getY(), 5.0);
    EXPECT_DOUBLE_EQ(v.getZ(), 6.0);
}

TEST(Vector3DTest, AssignmentOperator)
{
    Vector3D v1(1.0, 2.0, 3.0);
    Vector3D v2(4.0, 5.0, 6.0);
    v2 = v1;
    EXPECT_DOUBLE_EQ(v2.getX(), 1.0);
    EXPECT_DOUBLE_EQ(v2.getY(), 2.0);
    EXPECT_DOUBLE_EQ(v2.getZ(), 3.0);
}

TEST(Vector3DTest, DefaultConstructorDeleted)
{
    EXPECT_FALSE((std::is_default_constructible<Vector3D>::value));
}

TEST(Vector3DTest, EqualityOperator)
{
    Vector3D v1(1.0, 2.0, 3.0);
    Vector3D v2(1.0, 2.0, 3.0);
    Vector3D v3(4.0, 5.0, 6.0);

    EXPECT_TRUE(v1 == v2);
    EXPECT_FALSE(v1 == v3);
}

