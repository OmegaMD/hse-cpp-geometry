#include <cmath>
#include "polygon.hpp"
#include "vector.hpp"

Polygon::Polygon(const std::vector<Point>& p) : p(p) {}

Polygon::Polygon(std::initializer_list<Point> p) : p(p) {}

std::size_t Polygon::VerticesCount() const {
    return p.size();
}

const std::vector<Point>& Polygon::GetVertices() const {
    return p;
}

bool Polygon::IsConvex() const {
    std::size_t n = p.size();
    double sign = 0;
    for (std::size_t i = 0; i < n; i++) {
        const Point& q = p[(i + 1) % n];
        double d = Vector(p[i], q) % Vector(q, p[(i + 2) % n]);
        if (d * sign < 0)
            return false;
        if (d != 0)
            sign = d;
    }
    return sign != 0;
}

double Polygon::Perimeter() const {
    double sum = 0;
    for (std::size_t i = 0; i < p.size(); i++)
        sum += Distance(p[i], p[(i + 1) % p.size()]);
    return sum;
}

double Polygon::Area() const {
    double sum = 0;
    for (std::size_t i = 1; i + 1 < p.size(); i++)
        sum += Vector(p[0], p[i]) % Vector(p[0], p[i + 1]);
    return std::abs(sum) / 2;
}

bool Polygon::Equal(const Shape& s) const {
    const auto* q = dynamic_cast<const Polygon*>(&s);
    std::size_t n = p.size();
    if (!q || n != q->p.size())
        return false;
    for (std::size_t i = 0; i < n; i++) {
        if (p[0] != q->p[i])
            continue;
        bool fwd = true, rev = true;
        for (std::size_t j = 1; j < n; j++) {
            fwd = fwd && p[j] == q->p[(i + j) % n];
            rev = rev && p[j] == q->p[(i + n - j) % n];
        }
        if (fwd || rev)
            return true;
    }
    return n == 0;
}

bool Polygon::IsCongruentTo(const Shape& s) const {
    return IsSimilarTo(s) && std::abs(Perimeter() - s.Perimeter()) < Point::eps;
}

bool Polygon::Similar(const Polygon& q, std::size_t i, std::size_t step) const {
    std::size_t n = p.size();
    Vector a(p[0], p[1]), b(q.p[i], q.p[(i + step) % n]);
    a /= a * a;
    b /= b * b;
    bool same = true, mirror = true;
    for (std::size_t j = 2; j < n; j++) {
        Vector v(p[0], p[j]), u(q.p[i], q.p[(i + j * step) % n]);
        if (std::abs(a * v - b * u) > Point::eps)
            return false;
        double y1 = a % v, y2 = b % u;
        same = same && std::abs(y1 - y2) < Point::eps;
        mirror = mirror && std::abs(y1 + y2) < Point::eps;
        if (!same && !mirror)
            return false;
    }
    return true;
}

bool Polygon::IsSimilarTo(const Shape& s) const {
    const auto* q = dynamic_cast<const Polygon*>(&s);
    std::size_t n = p.size();
    if (!q || n != q->p.size())
        return false;
    if (n < 2)
        return true;
    for (std::size_t i = 0; i < n; i++) {
        if (Similar(*q, i, 1) || Similar(*q, i, n - 1))
            return true;
    }
    return false;
}

bool Polygon::ContainsPoint(const Point& q) const {
    bool inside = false;
    for (std::size_t i = 0; i < p.size(); i++) {
        const Point& a = p[i];
        const Point& b = p[(i + 1) % p.size()];
        if (q == a)
            return true;
        Vector ab(a, b), aq(a, q);
        double d = ab % aq;
        if (std::abs(d) <= Point::eps * abs(ab) && aq * Vector(b, q) <= 0)
            return true;
        if ((a.y > q.y) != (b.y > q.y) && (d > 0) == (b.y > a.y))
            inside = !inside;
    }
    return inside;
}

void Polygon::Rotate(const Point& ortho, double angle) {
    for (Point& q : p)
        q.Rotate(ortho, angle);
}

void Polygon::Reflect(const Line& l) {
    for (Point& q : p)
        q.Reflect(l);
}

void Polygon::Scale(const Point& ortho, double k) {
    for (Point& q : p)
        q.Scale(ortho, k);
}
