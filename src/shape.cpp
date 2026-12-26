#include "shape.hpp"

bool Shape::operator==(const Shape& s) const {
    return Equal(s);
}

void Shape::Reflect(const Point& p) {
    Scale(p, -1.0);
}
