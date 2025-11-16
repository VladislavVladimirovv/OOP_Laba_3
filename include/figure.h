#ifndef FIGURE_H
#define FIGURE_H

#include <iostream>
#include <utility>

class Figure
{
    friend std::ostream &operator<<(std::ostream &os, const Figure &figure);
    friend std::istream &operator>>(std::istream &is, Figure &figure);

public:
    virtual Figure *clone() const = 0;
    virtual bool operator==(const Figure &other) const = 0;
    virtual ~Figure() = default;
    virtual operator double() const = 0;
    virtual std::pair<double, double> center() const = 0;
    virtual void print(std::ostream &os) const = 0;
    virtual void read(std::istream &is) = 0;
};

#endif