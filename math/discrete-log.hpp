#pragma once

#include "math/util.hpp"
#include "math/barrett.hpp"

// min n>=0 s.t. x^n=y (mod m)
// gcd(x,m)=1
optional<long long> DiscreteLogCoprime(long long x, long long y, long long m) {
  assert(1 <= m && m <= numeric_limits<unsigned int>::max());
  assert(0 <= x && x < m);
  assert(0 <= y && y < m);
  assert(gcd(x, m) == 1);
  if (m == 1) return 0;
  Barrett bar(m);
  int B = max(1ll, Math::isqrt(m / 20));
  long long p = 1;
  unordered_map<long long, int> baby;
  for (int n = 0; n < B; n++) {
    if (p == y) return n;
    if (!baby.contains(p)) baby[p] = n;
    p = bar.mul(p, x);
  }
  long long z = Math::inv_mod(p, m);
  p = bar.mul(y, z);
  for (long long k = B; k < m; k += B) {
    if (baby.contains(p)) return k + baby[p];
    p = bar.mul(p, z);
  }
  return nullopt;
}

// min n>=0 s.t. x^n=y (mod m)
optional<long long> DiscreteLog(long long x, long long y, long long m) {
  assert(1 <= m && m <= numeric_limits<unsigned int>::max());
  assert(0 <= x && x < m);
  assert(0 <= y && y < m);
  if (m == 1) return 0;
  Barrett bar(m);
  int d = 0;
  long long p = 1;
  for (; (1ll << d) <= m; d++) {
    if (p == y) return d;
    p = bar.mul(p, x);
  }
  long long g = gcd(p, m);
  if (y % g != 0) return nullopt;
  m /= g;
  auto r = DiscreteLogCoprime(x % m, bar.mul(y / g, Math::inv_mod(p / g, m)) % m, m);
  if (r.has_value()) return d + r.value();
  return nullopt;
}

template <class mint>
optional<long long> DiscreteLog(mint x, mint a) { return DiscreteLog(x.val(), a.val(), mint::get_mod()); }
