#include <gtest/gtest.h>
#include "../include/array.h"
#include "../include/hexagon.h"
#include "../include/octagon.h"
#include "../include/triangle.h"
#include <memory>

TEST(ArrayTest, DefaultConstructor)
{
    Array arr;
    EXPECT_EQ(arr.getSize(), 0);
}

TEST(ArrayTest, AddFigures)
{
    Array arr;
    arr.add(std::make_unique<Hexagon>(0, 0, 1.0));
    arr.add(std::make_unique<Octagon>(1, 1, 2.0));
    arr.add(std::make_unique<Triangle>(2, 2, 3.0));

    EXPECT_EQ(arr.getSize(), 3);
}

TEST(ArrayTest, TotalAreaCalculation)
{
    Array arr;
    Hexagon hex(0, 0, 1.0);
    Triangle tri(0, 0, 1.0);

    double expected_total = static_cast<double>(hex) + static_cast<double>(tri);

    arr.add(std::make_unique<Hexagon>(hex));
    arr.add(std::make_unique<Triangle>(tri));

    EXPECT_NEAR(arr.totalArea(), expected_total, 1e-6);
}

TEST(ArrayTest, RemoveFigure)
{
    Array arr;
    arr.add(std::make_unique<Hexagon>(0, 0, 1.0));
    arr.add(std::make_unique<Octagon>(1, 1, 2.0));

    EXPECT_EQ(arr.getSize(), 2);

    auto removed = arr.remove(0);
    EXPECT_EQ(arr.getSize(), 1);
    EXPECT_NE(removed, nullptr);
}

TEST(ArrayTest, IndexOperator)
{
    Array arr;
    arr.add(std::make_unique<Hexagon>(0, 0, 1.0));

    Figure *fig = arr[0];
    EXPECT_NE(fig, nullptr);

    auto center = fig->center();
    EXPECT_NO_THROW(arr[0]->center());
}

TEST(ArrayTest, IndexOperatorOutOfRange)
{
    Array arr;
    EXPECT_THROW(arr[0], std::out_of_range);
}

TEST(ArrayTest, CopyConstructor)
{
    Array arr1;
    arr1.add(std::make_unique<Hexagon>(0, 0, 1.0));
    arr1.add(std::make_unique<Triangle>(1, 1, 2.0));

    Array arr2(arr1);

    EXPECT_EQ(arr1.getSize(), arr2.getSize());
    EXPECT_TRUE(arr1 == arr2);
}

TEST(ArrayTest, AssignmentOperator)
{
    Array arr1;
    arr1.add(std::make_unique<Hexagon>(0, 0, 1.0));

    Array arr2;
    arr2 = arr1;

    EXPECT_EQ(arr1.getSize(), arr2.getSize());
    EXPECT_TRUE(arr1 == arr2);
}

TEST(ArrayTest, MoveConstructor)
{
    Array arr1;
    arr1.add(std::make_unique<Hexagon>(0, 0, 1.0));
    size_t original_size = arr1.getSize();

    Array arr2(std::move(arr1));

    EXPECT_EQ(arr2.getSize(), original_size);
    EXPECT_EQ(arr1.getSize(), 0);
}

TEST(ArrayTest, EqualityOperator)
{
    Array arr1;
    Array arr2;

    arr1.add(std::make_unique<Hexagon>(0, 0, 1.0));
    arr2.add(std::make_unique<Hexagon>(0, 0, 1.0));

    EXPECT_TRUE(arr1 == arr2);

    arr2.add(std::make_unique<Triangle>(1, 1, 1.0));
    EXPECT_FALSE(arr1 == arr2);
}

TEST(ArrayTest, ResizeFunctionality)
{
    Array arr;
    for (int i = 0; i < 15; ++i)
    {
        arr.add(std::make_unique<Hexagon>(i, i, 1.0));
    }

    EXPECT_EQ(arr.getSize(), 15);
    EXPECT_NO_THROW(arr[14]->center());
}