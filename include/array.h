#ifndef ARRAY_H
#define ARRAY_H

#include "figure.h"
#include <cstddef>
#include <memory>

class Array
{
public:
    Array();
    Array(const Array &other);
    Array(Array &&other) noexcept;
    ~Array();

    Array &operator=(const Array &other);
    Array &operator=(Array &&other) noexcept;
    bool operator==(const Array &other) const;

    void add(std::unique_ptr<Figure> figure);
    std::unique_ptr<Figure> remove(size_t index);
    double totalArea() const;
    size_t getSize() const;

    Figure *operator[](size_t index);
    const Figure *operator[](size_t index) const;

private:
    Figure **figures;
    size_t size{0};
    size_t capacity{10};
    void resize();
};

#endif