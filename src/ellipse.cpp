#include <cmath>
#include <numbers>
#include <stdexcept>
#include "ellipse.hpp"
#include "vector.hpp"

Ellipse::Ellipse(const Point& f1, const Point& f2, double d) : a(d / 2), f1(f1), f2(f2) {}

std::pair<Point, Point> Ellipse::Focuses() const {
    return {f1, f2};
}

std::pair<Line, Line> Ellipse::Directrices() const {
    Vector v(f1, f2);
    if (abs(v) == 0)
        throw std::domain_error("Сircle has no directrices!");
    Vector d = v.unit() * (a / Eccentricity());
    Point p = Center() - d, q = Center() + d;
    return {Line(p, p + v.perp()), Line(q, q + v.perp())};
}

double Ellipse::Eccentricity() const {
    return a == 0 ? 0 : Distance(f1, f2) / (2 * a);
}

Point Ellipse::Center() const {
    return f1 + Vector(f1, f2) / 2;
}

double Ellipse::Perimeter() const {
    return 4 * a * std::comp_ellint_2(Eccentricity());
}

double Ellipse::Area() const {
    double c = Distance(f1, f2) / 2;
    return std::numbers::pi * a * std::sqrt((a - c) * (a + c));
}

bool Ellipse::Equal(const Shape& s) const {
    const auto* e = dynamic_cast<const Ellipse*>(&s);
    return e && std::abs(a - e->a) < Point::eps &&
           ((f1 == e->f1 && f2 == e->f2) || (f1 == e->f2 && f2 == e->f1));
}

bool Ellipse::IsCongruentTo(const Shape& s) const {
    const auto* e = dynamic_cast<const Ellipse*>(&s);
    return e && std::abs(a - e->a) < Point::eps &&
           std::abs(Distance(f1, f2) - Distance(e->f1, e->f2)) < Point::eps;
}

bool Ellipse::IsSimilarTo(const Shape& s) const {
    const auto* e = dynamic_cast<const Ellipse*>(&s);
    return e && std::abs(Eccentricity() - e->Eccentricity()) < Point::eps;
}

bool Ellipse::ContainsPoint(const Point& p) const {
    return Distance(f1, p) + Distance(f2, p) <= 2 * a + Point::eps;
}

void Ellipse::Rotate(const Point& p, double angle) {
    f1.Rotate(p, angle);
    f2.Rotate(p, angle);
}

void Ellipse::Reflect(const Line& l) {
    f1.Reflect(l);
    f2.Reflect(l);
}

void Ellipse::Scale(const Point& p, double k) {
    f1.Scale(p, k);
    f2.Scale(p, k);
    a *= std::abs(k);
}
