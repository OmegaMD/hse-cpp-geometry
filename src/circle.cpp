#include "circle.hpp"

Circle::Circle(const Point& p, double r) : Ellipse(p, p, 2 * r) {}

double Circle::Radius() const {
    return a;
}
