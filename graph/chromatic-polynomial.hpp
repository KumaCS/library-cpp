#pragma once

#include "set/power-projection-of-set-power-series.hpp"

template <class mint, int sz = 21, class G>
vector<mint> ChromaticPolynomial(const G& g) {
  static_assert(0 <= sz && sz < 31);
  int n = g.size();
  assert(0 <= n && n <= sz);
  if (n == 0) return {1};
  vector<int> adj(n);
  for (int x = 0; x < n; x++) {
    for (const auto& e : g[x]) {
      assert(0 <= e.to && e.to < n);
      if (e.to == x) return vector<mint>(n + 1);
      adj[x] |= 1 << e.to;
    }
  }
  vector<mint> a(1 << n), w(1 << n);
  a[0] = 1;
  for (int s = 1; s < (1 << n); s++) {
    int x = __builtin_ctz(s), t = s & (s - 1);
    if (!(adj[x] & t)) a[s] = a[t];
  }
  w.back() = 1;
  auto y = SetPowerSeries::power_projection<mint, sz>(a, w, n + 1);
  for (int k = 1; k <= n; k++) {
    mint inv = mint(k).inv();
    for (int i = n; i >= k; i--) y[i] = (y[i] - y[i - 1]) * inv;
  }
  vector<mint> p(n + 1);
  p[0] = y[n];
  for (int i = n - 1; i >= 0; i--) {
    for (int j = n - i; j > 0; j--) p[j] = p[j - 1] - i * p[j];
    p[0] = y[i] - i * p[0];
  }
  return p;
}

/**
 * @brief Chromatic Polynomial
 * @docs docs/graph/chromatic-polynomial.md
 */
