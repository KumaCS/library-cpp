#pragma once

#include "data-structure/range-min-query.hpp"

struct LCPTable {
  vector<int> idx;
  RangeMinQuery<int> rmq;

  LCPTable() {}
  LCPTable(const vector<int>& sa, const vector<int>& lcp) {
    int n = sa.size();
    for (int i = 0; i < n; i++) idx[sa[i]] = i;
    rmq = RangeMinQuery<int>(lcp);
  }
  // lcp(s[i:],s[j:])
  int lcp(int i, int j) {
    int x = idx[i], y = idx[j];
    if (x > y) swap(x, y);
    return rmq.query(x, y);
  }
};