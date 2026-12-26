#pragma once

class Vector;
class Line;

struct Point {
    static constexpr double eps = 1e-7;
    double x, y;
    Point();
    Point(double x, double y);
    bool operator==(const Point& p) const;
    bool operator!=(const Point& p) const;
    Point operator+(const Vector& v) const;
    Point operator-(const Vector& v) const;
    void Rotate(const Point& p, double angle);
    void Reflect(const Line& l);
    void Scale(const Point& p, double k);
};

double Distance(const Point& p1, const Point& p2);
