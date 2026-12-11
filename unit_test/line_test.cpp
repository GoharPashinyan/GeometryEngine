#include <gtest/gtest.h>
#include "geometry/kernel/line.h"


TEST(LineTest, Length)
{
    Point p1(0, 0, 0);
    Point p2(3, 4, 0);
    Line line(p1, p2);

    EXPECT_NEAR(line.Length(), 5, 1e-9);
}

