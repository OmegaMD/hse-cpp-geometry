#pragma once
#include <utility>
#include "shape.hpp"

class Ellipse : public Shape {
public:
    Ellipse(const Point& f1, const Point& f2, double d);
    std::pair<Point, Point> Focuses() const;
    std::pair<Line, Line> Directrices() const;
    double Eccentricity() const;
    Point Center() const;

    double Perimeter() const override;
    double Area() const override;
    bool IsCongruentTo(const Shape& s) const override;
    bool IsSimilarTo(const Shape& s) const override;
    bool ContainsPoint(const Point& p) const override;
    void Rotate(const Point& p, double angle) override;
    using Shape::Reflect;
    void Reflect(const Line& l) override;
    void Scale(const Point& p, double k) override;

protected:
    double a;

private:
    Point f1, f2;
    bool Equal(const Shape& s) const override;
};
