#include <cmath>
#include "line.hpp"

Line::Line() : Line(0.0, 0.0) {}

Line::Line(const Point& p1, const Point& p2) {
    a = p2.y - p1.y;
    b = p1.x - p2.x;
    c = -a * p1.x - b * p1.y;
    Normalize();
}

Line::Line(const Point& p, double k) : Line(k, p.y - k * p.x) {}

Line::Line(double k, double q) : a(k), b(-1.0), c(q) {
    Normalize();
}

void Line::Normalize() {
    double d = std::sqrt(a * a + b * b);
    a /= d;
    b /= d;
    c /= d;
}

bool Line::operator==(const Line& l) const {
    double k = a * l.a + b * l.b < 0 ? -1.0 : 1.0;
    return std::abs(a - k * l.a) < Point::eps &&
           std::abs(b - k * l.b) < Point::eps &&
           std::abs(c - k * l.c) < Point::eps;
}

bool Line::operator!=(const Line& l) const {
    return !(*this == l);
}

double Distance(const Line& l, const Point& p) {
    return std::abs(l.a * p.x + l.b * p.y + l.c);
}

double Distance(const Point& p, const Line& l) {
    return Distance(l, p);
}
