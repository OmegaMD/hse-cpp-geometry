#include <cmath>
#include "vector.hpp"

Vector::Vector() : x(0.0), y(0.0) {}

Vector::Vector(double x, double y) : x(x), y(y) {}

Vector::Vector(const Point& p) : x(p.x), y(p.y) {}

Vector::Vector(const Point& p1, const Point& p2) : x(p2.x - p1.x), y(p2.y - p1.y) {}

Vector Vector::operator+(const Vector& v) const {
    return Vector(x + v.x, y + v.y);
}

Vector Vector::operator-(const Vector& v) const {
    return Vector(x - v.x, y - v.y);
}

Vector Vector::operator*(double k) const {
    return Vector(x * k, y * k);
}

Vector Vector::operator/(double k) const {
    return Vector(x / k, y / k);
}

Vector& Vector::operator+=(const Vector& v) {
    x += v.x;
    y += v.y;
    return *this;
}

Vector& Vector::operator-=(const Vector& v) {
    x -= v.x;
    y -= v.y;
    return *this;
}

Vector& Vector::operator*=(double k) {
    x *= k;
    y *= k;
    return *this;
}

Vector& Vector::operator/=(double k) {
    x /= k;
    y /= k;
    return *this;
}

double Vector::operator*(const Vector& v) const {
    return x * v.x + y * v.y;
}

double Vector::operator%(const Vector& v) const {
    return x * v.y - y * v.x;
}

Vector Vector::perp() const {
    return Vector(-y, x);
}

Vector Vector::unit() const {
    return *this / abs(*this);
}

Vector Vector::normalize() {
    return *this /= abs(*this);
}

double abs(const Vector& v) {
    return std::sqrt(v.x * v.x + v.y * v.y);
}
