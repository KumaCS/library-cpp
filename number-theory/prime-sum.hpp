#pragma once
#include "math/util.hpp"

namespace PrimeSum {
using i64 = int64_t;
using i128 = __int128_t;
pair<vector<i64>, vector<i128>> table(i64 N) {
  assert(N >= 0);
  auto div = [fast = N <= 1000000000000LL](i64 a, i64 b) -> i64 { return fast ? i64(double(a) / b) : a / b; };
  vector<i64> xs{0};
  for (i64 x = N; x > 0; x = x == 1 ? 0 : div(N, div(N, x) + 1)) xs.push_back(x);
  vector<i128> sums(xs.size());
  for (size_t i = 1; i < xs.size(); i++) {
    i128 x = xs[i];
    sums[i] = x * (x + 1) / 2 - 1;
  }
  for (i64 p = 2, sq = Math::isqrt(N), xsz = xs.size(); p <= sq; p++) {
    if (sums[xsz - p] == sums[xsz - p + 1]) continue;
    i64 p2 = p * p, lim = sq / p;
    i128 prev = sums[xsz - p + 1];
    for (i64 i = 1; i < xsz && xs[i] >= p2; i++) {
      i64 j = i <= lim ? i * p : xsz - div(xs[i], p);
      sums[i] -= p * (sums[j] - prev);
    }
  }
  reverse(xs.begin(), xs.end());
  xs.pop_back();
  reverse(sums.begin(), sums.end());
  sums.pop_back();
  return {move(xs), move(sums)};
}
i128 sum(i64 N) {
  assert(N >= 0);
  if (N < 2) return 0;
  return table(N).second.back();
}
};  // namespace PrimeSum

/**
 * @brief 素数の総和
 * @docs docs/number-theory/prime-sum.md
 */
