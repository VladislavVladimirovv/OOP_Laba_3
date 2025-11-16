#ifndef OCTAGON_H
#define OCTAGON_H

#include "figure.h"
#include <iostream>
#include <cmath>

class Octagon : public Figure
{
public:
    Octagon() = default;
    Octagon(const double x_0, const double y_0, const double length);
    Octagon(const Octagon &other);

    operator double() const override;
    std::pair<double, double> center() const override;
    void print(std::ostream &os) const override;
    void read(std::istream &is) override;

    Figure *clone() const override;
    bool operator==(const Figure &other) const override;

private:
    double pointers[8][2] = {0};
    double length{0};
    void calculateVertices(double x_0, double y_0, double length);
};

#endif