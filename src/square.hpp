#pragma once
#include "rectangle.hpp"
#include "circle.hpp"

class Square : public Rectangle {
public:
    Square(const Point& p1, const Point& p2);
    Circle CircumscribedCircle() const;
    Circle InscribedCircle() const;
};
