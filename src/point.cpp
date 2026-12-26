#include <cmath>
#include <numbers>
#include "point.hpp"
#include "line.hpp"
#include "vector.hpp"

Point::Point() : x(0.0), y(0.0) {}

Point::Point(double x, double y) : x(x), y(y) {}

bool Point::operator==(const Point& p) const {
    return std::abs(x - p.x) < eps && std::abs(y - p.y) < eps;
}

bool Point::operator!=(const Point& p) const {
    return !(*this == p);
}

Point Point::operator+(const Vector& v) const {
    return Point(x + v.x, y + v.y);
}

Point Point::operator-(const Vector& v) const {
    return Point(x - v.x, y - v.y);
}

void Point::Rotate(const Point& p, double angle) {
    angle *= std::numbers::pi / 180.0;
    double c = std::cos(angle), s = std::sin(angle);
    Vector v(p, *this);
    *this = p + Vector(v.x * c - v.y * s, v.x * s + v.y * c);
}

void Point::Reflect(const Line& l) {
    double d = l.a * x + l.b * y + l.c;
    *this = *this - Vector(l.a, l.b) * (2 * d);
}

void Point::Scale(const Point& p, double k) {
    *this = p + Vector(p, *this) * k;
}

double Distance(const Point& p1, const Point& p2) {
    double dx = p1.x - p2.x, dy = p1.y - p2.y;
    return std::sqrt(dx * dx + dy * dy);
}
