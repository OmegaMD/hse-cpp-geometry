#pragma once
#include "ellipse.hpp"

class Circle : public Ellipse {
public:
    Circle(const Point& p, double r);
    double Radius() const;
};
