#include "../include/array.h"
#include <algorithm>
#include <stdexcept>

Array::Array() : capacity(10)
{
    figures = new Figure *[capacity];
}

Array::Array(const Array &other) : size(other.size), capacity(other.capacity)
{
    figures = new Figure *[capacity];
    for (size_t i = 0; i < size; i++)
    {
        figures[i] = other.figures[i]->clone();
    }
}

Array::Array(Array &&other) noexcept : figures(other.figures), size(other.size), capacity(other.capacity)
{
    other.figures = nullptr;
    other.size = 0;
    other.capacity = 0;
}

Array::~Array()
{
    for (size_t i = 0; i < size; i++)
    {
        delete figures[i];
    }
    delete[] figures;
}

Array &Array::operator=(const Array &other)
{
    if (this != &other)
    {
        for (size_t i = 0; i < size; i++)
        {
            delete figures[i];
        }
        delete[] figures;

        size = other.size;
        capacity = other.capacity;
        figures = new Figure *[capacity];
        for (size_t i = 0; i < size; i++)
        {
            figures[i] = other.figures[i]->clone();
        }
    }
    return *this;
}

Array &Array::operator=(Array &&other) noexcept
{
    if (this != &other)
    {
        for (size_t i = 0; i < size; i++)
        {
            delete figures[i];
        }
        delete[] figures;

        figures = other.figures;
        size = other.size;
        capacity = other.capacity;

        other.figures = nullptr;
        other.size = 0;
        other.capacity = 0;
    }
    return *this;
}

bool Array::operator==(const Array &other) const
{
    if (size != other.size)
        return false;
    for (size_t i = 0; i < size; i++)
    {
        if (!(*figures[i] == *other.figures[i]))
        {
            return false;
        }
    }
    return true;
}

void Array::add(std::unique_ptr<Figure> figure)
{
    if (size >= capacity)
        resize();
    figures[size++] = figure.release();
}

std::unique_ptr<Figure> Array::remove(size_t index)
{
    if (index >= size)
        throw std::out_of_range("...");

    auto figure = figures[index];

    for (size_t i = index; i < size - 1; i++)
    {
        figures[i] = figures[i + 1];
    }
    --size;
    figures[size] = nullptr;

    return std::unique_ptr<Figure>(figure);
}

double Array::totalArea() const
{
    double total = 0.0;
    for (size_t i = 0; i < size; i++)
    {
        total += (double)*figures[i];
    }
    return total;
}

size_t Array::getSize() const
{
    return size;
}

Figure *Array::operator[](size_t index)
{
    if (index >= size)
    {
        throw std::out_of_range("Index out of range");
    }
    return figures[index];
}

const Figure *Array::operator[](size_t index) const
{
    if (index >= size)
    {
        throw std::out_of_range("Index out of range");
    }
    return figures[index];
}

void Array::resize()
{
    capacity *= 2;
    Figure **new_figures = new Figure *[capacity];
    for (size_t i = 0; i < size; i++)
    {
        new_figures[i] = figures[i];
    }
    delete[] figures;
    figures = new_figures;
}