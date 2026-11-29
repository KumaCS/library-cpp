#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"

#include "template/template.hpp"
#include "number-theory/prime-residue.hpp"

using i64 = long long;
using i128 = __int128_t;

template <int m>
void check(i64 n) {
  auto [xs, count] = PrimeResidue::count<m>(n);
  auto [ys, sum] = PrimeResidue::sum<m>(n);
  assert(xs == ys);

  auto ps = PrimeSieve::table(n);
  array<i64, m> expected_count{};
  array<i128, m> expected_sum{};
  int j = 0;
  for (int i = 0; i < (int)xs.size(); i++) {
    while (j < (int)ps.size() && ps[j] <= xs[i]) {
      expected_count[ps[j] % m]++;
      expected_sum[ps[j] % m] += ps[j];
      j++;
    }
    assert(count[i] == expected_count);
    assert(sum[i] == expected_sum);
  }
}

template <int m = 1>
void check_small() {
  rep(n, 0, 101) check<m>(n);
  if constexpr (m < 12) check_small<m + 1>();
}

int main() {
  {
    auto [xs, count] = PrimeResidue::count<3>(10);
    auto [ys, sum] = PrimeResidue::sum<3, i64>(10);
    assert(xs == vector<i64>({1, 2, 3, 5, 10}));
    assert(xs == ys);
    assert((count.back() == array<i64, 3>{1, 1, 2}));
    assert((sum.back() == array<i64, 3>{3, 7, 7}));
  }
  check_small();
  check<137>(1000);
  check<7>(10000);
  check<20>(100000);
  check<1>(1000000);

  int A, B;
  in(A, B);
  out(A + B);
}
