#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"

#include "template/template.hpp"
#include "number-theory/prime-sum.hpp"
#include "number-theory/prime-count.hpp"
#include "number-theory/prime-sieve.hpp"

using i64 = int64_t;
using i128 = __int128_t;

void check(i64 n, const vector<i128>& expected) {
  auto [xs, sums] = PrimeSum::table(n);
  assert(xs == PrimeCount::table(n).first);
  assert(xs.size() == sums.size());
  assert(is_sorted(xs.begin(), xs.end()));
  assert(n == 0 ? xs.empty() : xs.front() == 1 && sums.front() == 0);
  for (size_t i = 0; i < xs.size(); i++) assert(sums[i] == expected[xs[i]]);
  assert(PrimeSum::sum(n) == expected[n]);
}

int main() {
  const int N = 1000000;
  vector<i128> expected(N + 1);
  for (int p : PrimeSieve::table(N)) expected[p] = p;
  for (int x = 1; x <= N; x++) expected[x] += expected[x - 1];
  for (int n = 0; n <= 1000; n++) check(n, expected);
  for (int p : {101, 997})
    for (int d = -1; d <= 1; d++) check(p * p + d, expected);
  check(N, expected);
  {
    auto [xs, sums] = PrimeSum::table(10);
    assert(xs == vector<i64>({1, 2, 3, 5, 10}));
    assert(sums == vector<i128>({0, 2, 5, 10, 17}));
  }
  {
    // https://oeis.org/A046731
    const char* values[] = {"0", "17", "1060", "76127", "5736396", "454396537", "37550402023",
                           "3203324994356", "279209790387276", "24739512092254535",
                           "2220822432581729238", "201467077743744681014"};
    auto [xs, sums] = PrimeSum::table(100000000000LL);
    i64 n = 1;
    for (const char* value : values) {
      i128 ans = 0;
      for (; *value; value++) ans = ans * 10 + (*value - '0');
      auto it = lower_bound(xs.begin(), xs.end(), n);
      assert(it != xs.end() && *it == n);
      assert(sums[it - xs.begin()] == ans);
      n *= 10;
    }
    assert(sums.back() > numeric_limits<i64>::max());
  }

  int A, B;
  in(A, B);
  out(A + B);
}
