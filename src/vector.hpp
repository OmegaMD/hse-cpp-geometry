#pragma once
#include "point.hpp"

class Vector {
public:
    double x, y;
    Vector();
    Vector(double x, double y);
    Vector(const Point& p);
    Vector(const Point& p1, const Point& p2);
    Vector operator+(const Vector& v) const;
    Vector operator-(const Vector& v) const;
    Vector operator*(double k) const;
    Vector operator/(double k) const;
    Vector& operator+=(const Vector& v);
    Vector& operator-=(const Vector& v);
    Vector& operator*=(double k);
    Vector& operator/=(double k);
    double operator*(const Vector& v) const;
    double operator%(const Vector& v) const;
    Vector perp() const;
    Vector unit() const;
    Vector normalize();
};

double abs(const Vector& v);
