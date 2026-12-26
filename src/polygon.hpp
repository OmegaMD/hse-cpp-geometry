#pragma once
#include <initializer_list>
#include <vector>
#include "shape.hpp"

class Polygon : public Shape {
public:
    Polygon(const std::vector<Point>& p);
    Polygon(std::initializer_list<Point> p);
    std::size_t VerticesCount() const;
    const std::vector<Point>& GetVertices() const;
    bool IsConvex() const;

    double Perimeter() const override;
    double Area() const override;
    bool IsCongruentTo(const Shape& s) const override;
    bool IsSimilarTo(const Shape& s) const override;
    bool ContainsPoint(const Point& q) const override;
    void Rotate(const Point& ortho, double angle) override;
    using Shape::Reflect;
    void Reflect(const Line& l) override;
    void Scale(const Point& ortho, double k) override;

protected:
    std::vector<Point> p;

private:
    bool Equal(const Shape& s) const override;
    bool Similar(const Polygon& q, std::size_t i, std::size_t step) const;
};
