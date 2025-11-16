#ifndef HEXAGON_H
#define HEXAGON_H

#include "figure.h"
#include <iostream>
#include <cmath>

class Hexagon : public Figure
{
public:
    Hexagon() = default;
    Hexagon(const double x_0, const double y_0, const double length);
    Hexagon(const Hexagon &other);

    operator double() const override;
    std::pair<double, double> center() const override;
    void print(std::ostream &os) const override;
    void read(std::istream &is) override;

    Figure *clone() const override;
    bool operator==(const Figure &other) const override;

private:
    double pointers[6][2] = {0};
    double length{0};
    void calculateVertices(double x_0, double y_0, double length);
};

#endif