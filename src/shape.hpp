#pragma once
#include "line.hpp"

class Shape {
public:
    virtual ~Shape() = default;
    virtual double Perimeter() const = 0;
    virtual double Area() const = 0;
    bool operator==(const Shape& s) const;
    virtual bool IsCongruentTo(const Shape& s) const = 0;
    virtual bool IsSimilarTo(const Shape& s) const = 0;
    virtual bool ContainsPoint(const Point& p) const = 0;
    virtual void Rotate(const Point& p, double angle) = 0;
    virtual void Reflect(const Point& p);
    virtual void Reflect(const Line& l) = 0;
    virtual void Scale(const Point& p, double k) = 0;

private:
    virtual bool Equal(const Shape& s) const = 0;
};
