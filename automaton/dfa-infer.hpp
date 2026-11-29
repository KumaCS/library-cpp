#pragma once

#include "automaton/dfa.hpp"

template <int c_min = 'a', int c_max = 'z'>
DFA<c_min, c_max> DFAInfer(int n, const vector<string>& accepted) {
  static_assert(c_min <= c_max);
  assert(n >= 0);
  constexpr int c_size = c_max - c_min + 1;
  vector<vector<int>> to(1, vector<int>(c_size, -1));
  vector<bool> final(1, false);
  for (const auto& s : accepted) {
    assert(s.size() <= (size_t)n);
    int p = 0;
    for (char c : s) {
      int k = c - c_min;
      assert(0 <= k && k < c_size);
      if (to[p][k] == -1) {
        to[p][k] = to.size();
        to.emplace_back(c_size, -1);
        final.push_back(false);
      }
      p = to[p][k];
    }
    final[p] = true;
  }
  int sink = to.size();
  to.emplace_back(c_size, sink);
  final.push_back(false);
  int size = to.size();
  for (auto& row : to)
    for (auto& q : row)
      if (q == -1) q = sink;

  vector<int> depth(size, -1), order{0};
  depth[0] = 0;
  for (int i = 0; i < (int)order.size(); i++)
    for (int q : to[order[i]])
      if (depth[q] == -1) {
        depth[q] = depth[order[i]] + 1;
        order.push_back(q);
      }

  // gap[p][q - p] は受理結果を区別する最短接尾辞長．区別できなければ size．
  vector<vector<int>> gap(size);
  for (int p = size - 1; p >= 0; p--) {
    gap[p].assign(size - p, size);
    for (int q = p + 1; q < size; q++) {
      int& d = gap[p][q - p];
      if (final[p] != final[q]) {
        d = 0;
      } else {
        for (int c = 0; c < c_size; c++) {
          int a = to[p][c], b = to[q][c];
          if (a > b) swap(a, b);
          d = min(d, gap[a][b - a] + 1);
        }
      }
    }
  }

  vector<int> index(size, -1), states;
  for (int q : order) {
    for (int p : states) {
      int a = min(p, q), b = max(p, q), d = gap[a][b - a];
      if (d == size || d > n - depth[q]) {
        index[q] = index[p];
        break;
      }
    }
    if (index[q] == -1) {
      index[q] = states.size();
      states.push_back(q);
    }
  }
  int size1 = states.size();
  vector<bool> final1(size1);
  vector<vector<int>> to1(size1, vector<int>(c_size));
  for (int i = 0; i < size1; i++) {
    final1[i] = final[states[i]];
    for (int c = 0; c < c_size; c++) to1[i][c] = index[to[states[i]][c]];
  }
  return DFA<c_min, c_max>(size1, 0, final1, to1);
}

/**
 * @brief 短い文字列の受理集合からの DFA 推定
 */
