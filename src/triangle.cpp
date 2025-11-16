#include "../include/triangle.h"

#include <iostream>
#include <cmath>
#include <iomanip>

Triangle::Triangle(const double x_0, const double y_0, const double length)
{
    this->length = length;
    calculateVertices(x_0, y_0, length);
};

Triangle::Triangle(const Triangle &other)
{
    this->length = other.length;
    for (int i = 0; i < 3; i++)
    {
        this->pointers[i][0] = other.pointers[i][0];
        this->pointers[i][1] = other.pointers[i][1];
    }
}

Triangle::operator double() const
{
    return (std::sqrt(3) / 4) * length * length;
}

std::pair<double, double> Triangle::center() const
{
    double x_0 = pointers[0][0];
    double y_0 = pointers[0][1];
    double h = length * std::sqrt(3) / 2;
    return {x_0 + length / 2, y_0 + h / 3};
}

void Triangle::print(std::ostream &os) const
{
    os << std::fixed << std::setprecision(2);

    for (size_t i = 0; i < 3; i++)
    {
        os << "(" << pointers[i][0] << ", " << pointers[i][1] << ")";
        if (i < 2)
            os << " ";
    }
}

void Triangle::read(std::istream &is)
{
    is >> pointers[0][0] >> pointers[0][1] >> length;
    calculateVertices(pointers[0][0], pointers[0][1], length);
}

Figure *Triangle::clone() const
{
    return new Triangle(*this);
}

bool Triangle::operator==(const Figure &other) const
{
    const Triangle *otherTriangle = dynamic_cast<const Triangle *>(&other);
    if (!otherTriangle)
        return false;

    if (length != otherTriangle->length)
        return false;

    for (int i = 0; i < 3; i++)
    {
        if (pointers[i][0] != otherTriangle->pointers[i][0] || pointers[i][1] != otherTriangle->pointers[i][1])
        {
            return false;
        }
    }
    return true;
}

void Triangle::calculateVertices(double x_0, double y_0, double length)
{
    double h = length * std::sqrt(3) / 2;
    pointers[0][0] = x_0;
    pointers[0][1] = y_0;
    pointers[1][0] = x_0 + length;
    pointers[1][1] = y_0;
    pointers[2][0] = x_0 + length / 2;
    pointers[2][1] = y_0 + h;
}