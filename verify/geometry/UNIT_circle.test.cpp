#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"

#include "template/template.hpp"
#include "geometry/circle.hpp"

int main() {
  Circle c{{0, 0}, 1};
  assert(intersect(c, Circle{{4, 0}, 1}) == 4);
  assert(intersect(c, Circle{{2, 0}, 1}) == 3);
  assert(intersect(c, Circle{{1, 0}, 1}) == 2);
  assert(intersect(c, Circle{{0.5, 0}, 0.5}) == 1);
  assert(intersect(c, Circle{{0, 0}, 0.5}) == 0);
  {
    auto [a, b] = cross_point_cl(c, Line{{-2, 0}, {2, 0}});
    assert(abs(a - Point{-1, 0}) < EPS && abs(b - Point{1, 0}) < EPS);
    auto [p, q] = cross_point_cl(c, Line{{-2, 1}, {2, 1}});
    assert(abs(p - Point{0, 1}) < EPS && abs(q - p) < EPS);
  }
  {
    auto [a, b] = cross_point_cc(c, Circle{{1, 0}, 1});
    for (Point p : {a, b}) {
      assert(equals(abs(p), 1) && equals(abs(p - Point{1, 0}), 1));
    }
    auto [p, q] = cross_point_cc(c, Circle{{2, 0}, 1});
    assert(abs(p - Point{1, 0}) < EPS && abs(q - p) < EPS);
  }
  {
    Point p{2, 0};
    auto [a, b] = tangent_points(c, p);
    for (Point q : {a, b}) assert(equals(abs(q), 1) && equals(dot(q, p - q), 0));
    auto [x, y] = tangent_points(c, {1, 0});
    assert(abs(x - Point{1, 0}) < EPS && abs(x - y) < EPS);
  }
  for (auto [d, count] : vector<pair<Real, int>>{{4, 4}, {2, 3}, {1, 2}})
    assert((int)common_tangents(c, Circle{{d, 0}, 1}).size() == count);
  assert(common_tangents(c, Circle{{0.5, 0}, 0.5}).size() == 1);
  assert(common_tangents(c, Circle{{0, 0}, 0.5}).empty());
  assert(equals(common_area(c, c), PI));
  assert(equals(common_area(c, Circle{{0, 0}, 0.5}), PI / 4));
  assert(equals(common_area(c, Circle{{2, 0}, 1}), 0));
  assert(equals(common_area(c, Circle{{1, 0}, 1}), 2 * PI / 3 - sqrt(Real(3)) / 2));
  mt19937 rng(1234567);
  for (int tc = 0; tc < 500; tc++) {
    Circle d{{Real(3 + rng() % 20), Real(int(rng() % 21) - 10)}, 0.5};
    auto tangents = common_tangents(c, d);
    assert(tangents.size() == 4);
    for (const Line& l : tangents) {
      assert(equals(abs(l.a - c.p), c.r) && equals(abs(l.b - d.p), d.r));
      assert(abs(dot(l.a - c.p, l.b - l.a)) < 1e-8);
      assert(abs(dot(l.b - d.p, l.b - l.a)) < 1e-8);
    }
    assert(equals(common_area(c, d), common_area(d, c)));
  }
  int a, b;
  in(a, b);
  out(a + b);
}
