#pragma once

#include "set/composite-set-power-series.hpp"

// O(N2^N) time
// adjacency matrix
template <class T, class M>
vector<T> CountConnectedSubgraph(const M& adj_mat) {
  const int n = adj_mat.size();
  vector<T> pow2(n * n + 1);
  pow2[0] = 1;
  for (int i = 1; i < (int)pow2.size(); i++) pow2[i] = pow2[i - 1] * 2;
  vector<int> g(n);
  for (int i = 0; i < n; i++)
    for (int j = i + 1; j < n; j++)
      if (adj_mat[i][j]) g[i] |= 1 << j;
  vector<T> f(1 << n);
  for (int b = 0; b < (1 << n); b++) {
    int c = 0;
    for (int i = 0; i < n; i++)
      if ((b >> i) & 1) c += popcount((unsigned)(g[i] & b));
    f[b] = pow2[c];
  }
  return SetPowerSeries::log_arbitrary(f);
}