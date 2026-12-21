#include <gtest/gtest.h>

#include "geometry/kernel/line.h"
#include "geometry/kernel/point.h"
#include "exception/geometry_exception.h"

TEST(LineTest, Constructor)
{
    Line line(Point(1, 2, 3), Point(4, 5, 6));
    auto data = line.getData();

    EXPECT_EQ(data.p1, Point(1, 2, 3));
    EXPECT_EQ(data.p2, Point(4, 5, 6));
    EXPECT_THROW(Line(Point(1, 2, 3), Point(1, 2, 3)), GeometryException);

}
TEST(LineTest, Length)
{
    Line line1(Point(0, 0, 0), Point(3, 4, 0));
    Line line2(Point(0, 0, 0), Point(1, 2, 2));
    
    EXPECT_NEAR(line1.Length(), 5, 1e-9);
    EXPECT_NEAR(line2.Length(), 3, 1e-9);
}
TEST(LineTest, GetData)
{
    Line line(Point(1, 2, 3), Point(4, 5, 6));

    auto data = line.getData();

    EXPECT_EQ(data.id, 0);
    EXPECT_EQ(data.p1, Point(1, 2, 3));
    EXPECT_EQ(data.p2, Point(4, 5, 6));
}
TEST(LineTest, SetData)
{
    Line line(Point(0, 0, 0), Point(3, 4, 0));

    Point p1(0, 0, 0);
    Point p2(6, 8, 0);

    line.setData(p1, p2);
    auto data = line.getData();

    EXPECT_EQ(data.p1, p1);
    EXPECT_EQ(data.p2, p2);
    EXPECT_DOUBLE_EQ(line.Length(), 10);
}