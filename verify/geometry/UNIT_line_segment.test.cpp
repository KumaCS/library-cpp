#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"

#include "template/template.hpp"
#include "geometry/segment.hpp"

int main() {
  Point a{0, 0}, b{2, 0};
  assert(ccw(a, b, {1, 1}) == 1);
  assert(ccw(a, b, {1, -1}) == -1);
  assert(ccw(a, b, {-1, 0}) == 2);
  assert(ccw(a, b, {3, 0}) == -2);
  assert(ccw(a, b, {1, 0}) == 0);
  Line horizontal{a, b}, vertical{{1, -1}, {1, 1}};
  assert(is_parallel(horizontal, Line{{0, 1}, {2, 1}}));
  assert(!is_parallel(horizontal, vertical));
  assert(is_orthogonal(horizontal, vertical));
  assert(abs(projection(horizontal, {1, 3}) - Point{1, 0}) < EPS);
  assert(abs(reflection(horizontal, {1, 3}) - Point{1, -3}) < EPS);
  assert(abs(cross_point_ll(horizontal, vertical) - Point{1, 0}) < EPS);
  assert(equals(distance_lp(horizontal, {1, 3}), 3));
  Segment s{a, b}, t{{1, -1}, {1, 1}}, far{{3, 1}, {3, 2}};
  assert(is_intersect_sp(s, {1, 0}) && !is_intersect_sp(s, {3, 0}));
  assert(is_intersect_ss(s, t) && !is_intersect_ss(s, far));
  assert(abs(cross_point_ss(s, t) - Point{1, 0}) < EPS);
  assert(is_intersect_ss(s, Segment{{2, 0}, {3, 0}}));
  assert(!is_intersect_ss(s, Segment{{3, 0}, {4, 0}}));
  assert(equals(distance_sp(s, {3, 0}), 1));
  assert(equals(distance_sp(Segment{a, a}, {3, 4}), 5));
  assert(equals(distance_ss(s, t), 0));
  assert(equals(distance_ss(s, far), sqrt(Real(2))));
  mt19937 rng(1234567);
  for (int tc = 0; tc < 1000; tc++) {
    auto point = [&]() { return Point{Real(int(rng() % 101) - 50), Real(int(rng() % 101) - 50)}; };
    Line l{point(), point()};
    if (l.a == l.b) continue;
    Point p = point(), q = projection(l, p), r = reflection(l, p);
    assert(abs(cross(l.b - l.a, q - l.a)) < 1e-8);
    assert(abs(dot(l.b - l.a, p - q)) < 1e-8);
    assert(abs((p + r) / 2 - q) < 1e-8);
    assert(abs(reflection(l, r) - p) < 1e-8);
  }
  int x, y;
  in(x, y);
  out(x + y);
}
