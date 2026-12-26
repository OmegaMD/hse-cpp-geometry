#pragma once
#include "point.hpp"

class Line {
public:
    double a, b, c;
    Line();
    Line(const Point& p1, const Point& p2);
    Line(const Point& p, double k);
    Line(double k, double q);
    bool operator==(const Line& l) const;
    bool operator!=(const Line& l) const;

private:
    void Normalize();
};

double Distance(const Line& l, const Point& p);
double Distance(const Point& p, const Line& l);
