#pragma once

#include "algebraic-structure/magma.hpp"
#include "data-structure/sparse-table.hpp"

template <class M, int LOG = 4>
REQUIRES(Magma<M>)
struct FastSparseTable {
  using T = typename M::value_type;

 private:
  int n;
  vector<T> data, pre, suf;
  SparseTable<M> st;

 public:
  FastSparseTable() : n(0) {}
  FastSparseTable(const vector<T>& ar) : n(ar.size()), data(ar), pre(ar), suf(ar) {
    const int MASK = (1 << LOG) - 1;
    for (int i = 1; i < n; i++)
      if (i & MASK) pre[i] = M::op(pre[i - 1], pre[i]);
    for (int i = n - 1; i > 0; i--)
      if (i & MASK) suf[i - 1] = M::op(suf[i - 1], suf[i]);
    const int m = n >> LOG;
    vector<T> b(m);
    for (int i = 0; i < m; i++) b[i] = suf[i << LOG];
    st = SparseTable<M>(b);
  }
  T prod(int l, int r) const  // [l,r)
  {
    assert(0 <= l && l < r && r <= n);
    r--;
    int a = l >> LOG, b = r >> LOG;
    if (a + 1 < b) {
      return M::op(M::op(suf[l], st.prod(a + 1, b)), pre[r]);
    } else if (a + 1 == b) {
      return M::op(suf[l], pre[r]);
    } else {
      T p = data[l];
      for (int i = l + 1; i <= r; i++) p = M::op(p, data[i]);
      return p;
    }
  }
};
