#pragma once
#include <utility>
#include "polygon.hpp"

class Rectangle : public Polygon {
public:
    Rectangle(const Point& p1, const Point& p2, double k);
    Point Center() const;
    std::pair<Line, Line> Diagonals() const;
};
