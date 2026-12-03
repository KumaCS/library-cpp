#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"

#include "template/template.hpp"
#include "segment-tree/lazy-segment-tree-util.hpp"

int main() {
  mt19937 rng(1234567);
  for (int n : {0, 1, 2, 3, 16, 33}) {
    LazySegmentTreeAddSum<long long> zero(n);
    assert(zero.prod(0, n) == 0);
    vector<long long> a(n);
    for (auto& x : a) x = (int)(rng() % 21) - 10;
    LazySegmentTreeAddSum<long long> seg(a);
    for (int step = 0; step < 2000; step++) {
      int l = rng() % (n + 1), r = rng() % (n + 1);
      if (l > r) swap(l, r);
      long long x = (int)(rng() % 21) - 10;
      int type = rng() % 5;
      if (type == 0 && n) {
        int p = rng() % n;
        seg.set(p, x), a[p] = x;
      } else if (type == 1 && n) {
        int p = rng() % n;
        seg.apply(p, x), a[p] += x;
      } else if (type == 2) {
        seg.apply(l, r, x);
        for (int i = l; i < r; i++) a[i] += x;
      } else {
        assert(seg.prod(l, r) == accumulate(a.begin() + l, a.begin() + r, 0LL));
      }
    }
    for (int i = 0; i < n; i++) assert(seg.get(i) == a[i]);
  }
  int a, b;
  in(a, b);
  out(a + b);
}
