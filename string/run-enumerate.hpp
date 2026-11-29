#pragma once

#include "string/z-algorithm.hpp"
#include "string/suffix-array.hpp"
#include "string/lcp-array.hpp"
#include "data-structure/range-min-query.hpp"
#include "data-structure/simple-stack.hpp"

struct Run {
  int l, r, p;
};
vector<Run> RunEnumerate(const string& s) {
  int n = s.size();
  if (n <= 1) return {};
  vector<int> sa = SuffixArray(s);
  vector<int> lcpa = LCPArray(s, sa);
  RangeMinQuery<int> rmq(lcpa);
  vector<int> ma(n);
  vector<int> ma_idx(n, -1);
  SimpleStack<int> st(n);
  for (int i = 0; i < n; i++) {
    int x = sa[i];
    while (!st.empty() && sa[st.top()] >= x) st.pop();
    if (!st.empty()) {
      int q = rmq.query(st.top(), i);
      if (q > ma[x]) {
        ma[x] = q;
        ma_idx[x] = sa[st.top()];
      }
    }
    st.push(i);
  }
  st.clear();
  for (int i = n - 1; i >= 0; i--) {
    int x = sa[i];
    while (!st.empty() && sa[st.top()] >= x) st.pop();
    if (!st.empty()) {
      int q = rmq.query(i, st.top());
      if (q > ma[x]) {
        ma[x] = q;
        ma_idx[x] = sa[st.top()];
      }
    }
    st.push(i);
  }
  vector<int> sf{0}, sf_prev;
  for (int k = 0; k < n;) {
    int t = ma[k];
    if (t == 0) {
      sf_prev.push_back(-1);
      sf.push_back(++k);
    } else {
      sf_prev.push_back(ma_idx[k]);
      sf.push_back(k += t);
    }
  }
  int m = sf.size() - 1;
  vector<vector<Run>> run_by_r(n + 1);
  string utu, rtut;
  for (int i = 1; i < m; i++) {
    int k = sf[i];
    int tsz = min(2 * (sf[i] - sf[i - 1]) + (sf[i + 1] - sf[i]), k);
    int usz = sf[i + 1] - sf[i];
    // t = s[k - tsz : k], u = s[k : k + usz]
    utu.clear();
    utu.reserve(2 * usz + tsz);
    utu.append(s, k, usz);
    utu.append(s, k - tsz, tsz + usz);
    rtut.clear();
    rtut.reserve(2 * tsz + usz);
    rtut.append(s.rend() - k, s.rend() - k + tsz);
    rtut.append(s.rend() - k - usz, s.rend() - k + tsz);
    auto za_r = ZAlgorithm(utu);   // u + t + u
    auto za_l = ZAlgorithm(rtut);  // rev(t) + rev(u) + rev(t)
    for (int p = 1; p <= usz; p++) {
      int R = min(za_r[p], usz - p);
      int L = min(za_l[tsz + usz - p], tsz);
      if (L + R >= p) {
        int l = k - L, r = k + p + R;
        if ((l == 0 || s[l - 1] != s[l - 1 + p]) && (r == n || s[r] != s[r - p]))
          run_by_r[r].push_back({l, r, p});
      }
    }
    swap(tsz, usz);
    swap(za_r, za_l);
    for (int p = 1; p <= usz; p++) {
      int R = min(za_r[p], usz - p);
      int L = min(za_l[tsz + usz - p], tsz);
      if (L + R >= p) {
        int l = k - p - R, r = k + L;
        if ((l == 0 || s[l - 1] != s[l - 1 + p]) && (r == n || s[r] != s[r - p]))
          run_by_r[r].push_back({l, r, p});
      }
    }
  }
  {
    string rs(s.rbegin(), s.rend());
    auto za = ZAlgorithm(rs);
    for (int p = 1; p <= n / 2; p++) {
      int L = za[p];
      if (L >= p) run_by_r[n].push_back({n - p - L, n, p});
    }
  }
  vector<int> seen(n, -1);
  vector<vector<Run>> runs(n + 1);
  for (int r = 0; r <= n; r++) {
    for (auto [l, _, p] : run_by_r[r]) {
      if (seen[l] != r) {
        seen[l] = r;
        runs[l].push_back({l, r, p});
      } else {
        runs[l].back().p = min(runs[l].back().p, p);
      }
    }
  }
  for (int i = 0; i < m; i++) {
    if (sf_prev[i] == -1) continue;
    int q = sf_prev[i], d = sf[i] - q;
    for (int l = sf[i] + 1; l < sf[i + 1]; l++) {
      vector<Run> runs_new;
      int src = l - d, B = q + (sf[i + 1] - sf[i]);
      for (auto [_, r, p] : runs[src]) {
        if (r >= B) break;
        runs_new.push_back({l, r + d, p});
      }
      for (auto run : runs[l]) runs_new.push_back(run);
      swap(runs[l], runs_new);
    }
  }
  int ret_size = 0;
  for (int l = 0; l < n; l++) ret_size += runs[l].size();
  vector<Run> ret;
  ret.reserve(ret_size);
  for (int l = 0; l < n; l++)
    for (auto run : runs[l]) ret.push_back(run);
  return ret;
}