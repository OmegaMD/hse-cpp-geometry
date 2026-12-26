#include "triangle.hpp"
#include "vector.hpp"

Triangle::Triangle(const Point& a, const Point& b, const Point& c) : Polygon{a, b, c} {}

Circle Triangle::CircumscribedCircle() const {
    Vector a(p[0], p[1]), b(p[0], p[2]);
    Vector v = (a.perp() * (b * b) - b.perp() * (a * a)) / (2 * (a % b));
    return Circle(p[0] + v, abs(v));
}

Circle Triangle::InscribedCircle() const {
    double a = Distance(p[1], p[2]);
    double b = Distance(p[0], p[2]);
    double c = Distance(p[0], p[1]);
    double per = a + b + c;
    Vector v = (Vector(p[0], p[1]) * b + Vector(p[0], p[2]) * c) / per;
    return Circle(p[0] + v, 2 * Area() / per);
}

Point Triangle::Centroid() const {
    return p[0] + (Vector(p[0], p[1]) + Vector(p[0], p[2])) / 3;
}

Point Triangle::Orthocenter() const {
    Point ortho = CircumscribedCircle().Center();
    return ortho + Vector(ortho, Centroid()) * 3;
}

Line Triangle::EulerLine() const {
    return Line(Centroid(), Orthocenter());
}

Circle Triangle::NinePointsCircle() const {
    Circle c = CircumscribedCircle();
    Point ortho = c.Center();
    return Circle(ortho + Vector(ortho, Centroid()) * 1.5, c.Radius() / 2);
}
