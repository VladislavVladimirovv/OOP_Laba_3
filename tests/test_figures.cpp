#include <gtest/gtest.h>
#include "../include/hexagon.h"
#include "../include/octagon.h"
#include "../include/triangle.h"
#include <cmath>
#include <sstream>

TEST(HexagonTest, ConstructorAndArea)
{
    Hexagon hex(0, 0, 1.0);
    double expected_area = (3 * std::sqrt(3) / 2) * 1.0 * 1.0;
    EXPECT_NEAR(static_cast<double>(hex), expected_area, 1e-6);
}

TEST(HexagonTest, CenterCalculation)
{
    Hexagon hex(0, 0, 2.0);
    auto center = hex.center();
    double h = 2.0 * std::sqrt(3) / 2;
    EXPECT_NEAR(center.first, 1.0, 1e-6);
    EXPECT_NEAR(center.second, h, 1e-6);
}

TEST(HexagonTest, CopyConstructor)
{
    Hexagon hex1(1, 1, 3.0);
    Hexagon hex2(hex1);
    EXPECT_TRUE(hex1 == hex2);
}

TEST(HexagonTest, EqualityOperator)
{
    Hexagon hex1(0, 0, 1.0);
    Hexagon hex2(0, 0, 1.0);
    Hexagon hex3(1, 1, 2.0);

    EXPECT_TRUE(hex1 == hex2);
    EXPECT_FALSE(hex1 == hex3);
}

TEST(HexagonTest, InputOutput)
{
    Hexagon hex;
    std::stringstream ss;
    ss << "0 0 1.0";
    ss >> hex;

    std::stringstream output;
    hex.print(output);

    EXPECT_FALSE(output.str().empty());
}

TEST(OctagonTest, ConstructorAndArea)
{
    Octagon oct(0, 0, 1.0);
    double expected_area = 2 * (1 + std::sqrt(2)) * 1.0 * 1.0;
    EXPECT_NEAR(static_cast<double>(oct), expected_area, 1e-6);
}

TEST(OctagonTest, CenterCalculation)
{
    Octagon oct(0, 0, 1.0);
    auto center = oct.center();
    double offset = 1.0 * (std::sqrt(2) / 2);
    EXPECT_NEAR(center.first, 0.5, 1e-6);
    EXPECT_NEAR(center.second, offset + 0.5, 1e-6);
}

TEST(OctagonTest, CopyConstructor)
{
    Octagon oct1(2, 2, 1.5);
    Octagon oct2(oct1);
    EXPECT_TRUE(oct1 == oct2);
}

TEST(TriangleTest, ConstructorAndArea)
{
    Triangle tri(0, 0, 2.0);
    double expected_area = (std::sqrt(3) / 4) * 2.0 * 2.0;
    EXPECT_NEAR(static_cast<double>(tri), expected_area, 1e-6);
}

TEST(TriangleTest, CenterCalculation)
{
    Triangle tri(0, 0, 2.0);
    auto center = tri.center();
    double h = 2.0 * std::sqrt(3) / 2;
    EXPECT_NEAR(center.first, 1.0, 1e-6);
    EXPECT_NEAR(center.second, h / 3, 1e-6);
}

TEST(TriangleTest, CopyConstructor)
{
    Triangle tri1(0, 0, 3.0);
    Triangle tri2(tri1);
    EXPECT_TRUE(tri1 == tri2);
}

TEST(FigurePolymorphismTest, CloneMethod)
{
    Hexagon *hex = new Hexagon(0, 0, 1.0);
    Figure *cloned = hex->clone();

    EXPECT_TRUE(*hex == *cloned);
    EXPECT_NE(hex, cloned);

    delete hex;
    delete cloned;
}

TEST(FigurePolymorphismTest, DifferentTypesNotEqual)
{
    Hexagon hex(0, 0, 1.0);
    Triangle tri(0, 0, 1.0);

    EXPECT_FALSE(hex == tri);
}