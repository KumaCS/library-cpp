#pragma once

#include "number-theory/lucy-dp.hpp"

namespace PrimeResidue {
using ll = long long;

namespace internal {
template <class T>
T triangular(ll n) {
  if (n % 2 == 0) return T(n / 2) * T(n + 1);
  return T(n) * T((n + 1) / 2);
}

template <int m, class T>
struct Value {
  static_assert(m >= 1);
  array<T, m> value{};
  int point = -1;
  Value operator-(const Value& rhs) const {
    Value ret;
    for (int k = 0; k < m; k++) ret.value[k] = value[k] - rhs.value[k];
    return ret;
  }
  Value& operator-=(const Value& rhs) {
    for (int k = 0; k < m; k++) value[k] -= rhs.value[k];
    point = -1;
    return *this;
  }
  Value operator*(const Value& rhs) const {
    assert(point == -1 && rhs.point != -1);
    int b = rhs.point;
    Value ret;
    for (int a = 0; a < m; a++)
      ret.value[(ll)a * b % m] += value[a] * rhs.value[b];
    return ret;
  }
};

template <int m, class T, class F, class G>
pair<vector<ll>, vector<array<T, m>>> run(ll n, F point_coefficient, G prefix_coefficient) {
  if (n == 0) return {};

  function<Value<m, T>(ll)> point_value = [&](ll x) {
    Value<m, T> v;
    int k = x % m;
    v.value[k] = point_coefficient(x);
    v.point = k;
    return v;
  };
  function<Value<m, T>(ll)> prefix_sum = [&](ll x) {
    Value<m, T> v;
    for (int k = 0; k < m; k++) v.value[k] = prefix_coefficient(x, k);
    return v;
  };

  auto [xs, vs] = LucyDP<Value<m, T>>(n, point_value, prefix_sum);
  vector<array<T, m>> result;
  result.reserve(vs.size());
  for (auto& v : vs) result.push_back(move(v.value));
  return {move(xs), move(result)};
}
};  // namespace internal

template <int m>
pair<vector<ll>, vector<array<ll, m>>> count(ll n) {
  static_assert(m >= 1);
  assert(n >= 0);
  return internal::run<m, ll>(n, [](ll) { return 1LL; }, [&](ll x, int k) {
    ll rem = x % m;
    return x / m + (k > 0 && k <= rem);
  });
}

template <int m, class T = __int128_t>
pair<vector<ll>, vector<array<T, m>>> sum(ll n) {
  static_assert(m >= 1);
  assert(n >= 0);
  return internal::run<m, T>(n, [](ll x) { return T(x); }, [&](ll x, int k) {
    ll count = x / m + (k > 0 && k <= x % m);
    if (count == 0) return T(0);
    ll first = k == 0 ? m : k;
    return T(count) * T(first) + T(m) * internal::triangular<T>(count - 1);
  });
}
};  // namespace PrimeResidue

/**
 * @brief 素数の剰余類別集計
 * @docs docs/number-theory/prime-residue.md
 */
