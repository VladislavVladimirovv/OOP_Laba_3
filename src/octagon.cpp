#include "../include/octagon.h"

#include <iostream>
#include <cmath>
#include <iomanip>

Octagon::Octagon(const double x_0, const double y_0, const double length)
{
    this->length = length;
    calculateVertices(x_0, y_0, length);
};

Octagon::Octagon(const Octagon &other)
{
    this->length = other.length;
    for (int i = 0; i < 8; i++)
    {
        this->pointers[i][0] = other.pointers[i][0];
        this->pointers[i][1] = other.pointers[i][1];
    }
}

Octagon::operator double() const
{
    return 2 * (1 + std::sqrt(2)) * length * length;
}

std::pair<double, double> Octagon::center() const
{
    double x_0 = pointers[0][0];
    double y_0 = pointers[0][1];
    double offset = length * (std::sqrt(2) / 2);
    return {x_0 + length / 2, y_0 + offset + length / 2};
}

void Octagon::print(std::ostream &os) const
{
    os << std::fixed << std::setprecision(2);

    for (size_t i = 0; i < 8; i++)
    {
        os << "(" << pointers[i][0] << ", " << pointers[i][1] << ")";
        if (i < 7)
            os << " ";
    }
}

void Octagon::read(std::istream &is)
{
    is >> pointers[0][0] >> pointers[0][1] >> length;
    calculateVertices(pointers[0][0], pointers[0][1], length);
}

Figure *Octagon::clone() const
{
    return new Octagon(*this);
}

bool Octagon::operator==(const Figure &other) const
{
    const Octagon *otherOctagon = dynamic_cast<const Octagon *>(&other);
    if (!otherOctagon)
        return false;

    if (length != otherOctagon->length)
        return false;

    for (int i = 0; i < 8; i++)
    {
        if (pointers[i][0] != otherOctagon->pointers[i][0] || pointers[i][1] != otherOctagon->pointers[i][1])
        {
            return false;
        }
    }
    return true;
}

void Octagon::calculateVertices(double x_0, double y_0, double length)
{
    double offset = length * (std::sqrt(2) / 2);
    pointers[0][0] = x_0;
    pointers[0][1] = y_0;

    pointers[1][0] = x_0 + length;
    pointers[1][1] = y_0;

    pointers[2][0] = x_0 + length + offset;
    pointers[2][1] = y_0 + offset;

    pointers[3][0] = x_0 + length + offset;
    pointers[3][1] = y_0 + offset + length;

    pointers[4][0] = x_0 + length;
    pointers[4][1] = y_0 + 2 * offset + length;

    pointers[5][0] = x_0;
    pointers[5][1] = y_0 + 2 * offset + length;

    pointers[6][0] = x_0 - offset;
    pointers[6][1] = y_0 + offset + length;

    pointers[7][0] = x_0 - offset;
    pointers[7][1] = y_0 + offset;
}