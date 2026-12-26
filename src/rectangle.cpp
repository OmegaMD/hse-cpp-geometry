#include "rectangle.hpp"
#include "vector.hpp"

Rectangle::Rectangle(const Point& p1, const Point& p2, double k) : Polygon{} {
    if (k > 1)
        k = 1 / k;
    Vector d(p1, p2);
    Vector v = (d * k + d.perp()) * (k / (1 + k * k));
    p = {p1, p1 + v, p2, p2 - v};
}

Point Rectangle::Center() const {
    return p[0] + Vector(p[0], p[2]) / 2;
}

std::pair<Line, Line> Rectangle::Diagonals() const {
    return {Line(p[0], p[2]), Line(p[1], p[3])};
}
