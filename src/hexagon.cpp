#include "../include/hexagon.h"

#include <iostream>
#include <cmath>
#include <iomanip>

Hexagon::Hexagon(const double x_0, const double y_0, const double length)
{
    this->length = length;
    calculateVertices(x_0, y_0, length);
};

Hexagon::Hexagon(const Hexagon &other)
{
    this->length = other.length;
    for (int i = 0; i < 6; i++)
    {
        this->pointers[i][0] = other.pointers[i][0];
        this->pointers[i][1] = other.pointers[i][1];
    }
}

Figure *Hexagon::clone() const
{
    return new Hexagon(*this);
}

bool Hexagon::operator==(const Figure &other) const
{
    const Hexagon *otherHexagon = dynamic_cast<const Hexagon *>(&other);
    if (!otherHexagon)
        return false;

    if (length != otherHexagon->length)
        return false;

    for (int i = 0; i < 6; i++)
    {
        if (pointers[i][0] != otherHexagon->pointers[i][0] || pointers[i][1] != otherHexagon->pointers[i][1])
        {
            return false;
        }
    }
    return true;
}

Hexagon::operator double() const
{
    return (3 * std::sqrt(3) / 2) * length * length;
}

std::pair<double, double> Hexagon::center() const
{
    double x_0 = pointers[0][0];
    double y_0 = pointers[0][1];
    double h = length * std::sqrt(3) / 2;
    return {x_0 + length / 2, y_0 + h};
}

void Hexagon::print(std::ostream &os) const
{
    os << std::fixed << std::setprecision(2);

    for (size_t i = 0; i < 6; i++)
    {
        os << "(" << pointers[i][0] << ", " << pointers[i][1] << ")";
        if (i < 5)
            os << " ";
    }
}

void Hexagon::read(std::istream &is)
{

    double x_0{0}, y_0{0};
    is >> x_0 >> y_0 >> length;
    calculateVertices(x_0, y_0, length);
}

void Hexagon::calculateVertices(double x_0, double y_0, double length)
{
    double h = length * std::sqrt(3) / 2;
    pointers[0][0] = x_0;
    pointers[0][1] = y_0;
    pointers[1][0] = x_0 + length;
    pointers[1][1] = y_0;
    pointers[2][0] = x_0 + length * 1.5;
    pointers[2][1] = y_0 + h;
    pointers[3][0] = x_0 + length;
    pointers[3][1] = y_0 + 2 * h;
    pointers[4][0] = x_0;
    pointers[4][1] = y_0 + 2 * h;
    pointers[5][0] = x_0 - length * 0.5;
    pointers[5][1] = y_0 + h;
}