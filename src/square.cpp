#include "square.hpp"

Square::Square(const Point& p1, const Point& p2) : Rectangle(p1, p2, 1) {}

Circle Square::CircumscribedCircle() const {
    return Circle(Center(), Distance(p[0], p[2]) / 2);
}

Circle Square::InscribedCircle() const {
    return Circle(Center(), Distance(p[0], p[1]) / 2);
}
