#pragma once
#include "binary-search-tree/rbst-base.hpp"

template <typename T>
struct RBSTReversibleArrayNode {
  typename RBSTBase<RBSTReversibleArrayNode>::Ptr l, r;
  T key;
  int cnt;
  bool rev;
  RBSTReversibleArrayNode(const T& t = T()) : l(), r(), key(t), cnt(1), rev(false) {}
};

template <class T>
struct RBSTReversibleArray : RBSTBase<RBSTReversibleArrayNode<T>> {
  using Node = RBSTArrayNode<T>;
  using base = RBSTBase<Node>;
  using base::merge;
  using base::split;
  using typename base::Ptr;

  RBSTArray() = default;
  T get(Ptr& t, int k) {
    auto x = split(t, k);
    auto y = split(x.second, 1);
    T v = y.first->key;
    t = merge(x.first, merge(y.first, y.second));
    return v;
  }
  void set(Ptr& t, int k, T v) {
    auto x = split(t, k);
    auto y = split(x.second, 1);
    y.first->key = v;
    t = merge(x.first, merge(y.first, y.second));
  }
  void reverse(Ptr& t, int l, int r) {
    if (l >= r) return;
    auto x = split(t, l);
    auto y = split(x.second, r - l);
    toggle(y.first);
    t = merge(x.first, merge(y.first, y.second));
  }

 protected:
  Ptr update(Ptr t) override {
    t->cnt = 1;
    if (t->l) t->cnt += t->l->cnt;
    if (t->r) t->cnt += t->r->cnt;
    return t;
  }
  void push(Ptr t) override {
    if (!t->rev) return;
    if (t->l) toggle(t->l);
    if (t->r) toggle(t->r);
    t->rev = false;
  }

 private:
  void toggle(Ptr t) {
    swap(t->l, t->r);
    swap(t->sum, t->rev_sum);
    t->rev ^= true;
  }
};

/**
 * @brief 挿入/削除の可能な配列 (乱択二分探索木)
 */