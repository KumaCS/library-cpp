#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"

#include "template/template.hpp"
#include "flow/max-flow.hpp"

int main() {
  {
    MaxFlow<long long> g(2);
    int id = g.add_edge(0, 1, 1LL << 40);
    assert(g.flow(0, 1, 7) == 7);
    assert(g.get_edge(id).flow == 7);
    assert(g.flow(0, 1) == (1LL << 40) - 7);
    g.change_edge(id, 10, 0);
    assert(g.flow(0, 1) == 10);
  }
  mt19937 rng(1234567);
  for (int tc = 0; tc < 500; tc++) {
    int n = 2 + rng() % 7;
    MaxFlow<long long> g(n);
    vector<tuple<int, int, long long>> edges;
    for (int i = 0, m = rng() % 40; i < m; i++) {
      int u = rng() % n, v = rng() % n;
      long long cap = rng() % 20;
      edges.emplace_back(u, v, cap);
      assert(g.add_edge(u, v, cap) == i);
    }
    long long want = numeric_limits<long long>::max();
    for (int mask = 0; mask < (1 << n); mask++) {
      if (!(mask & 1) || (mask >> (n - 1) & 1)) continue;
      long long cut = 0;
      for (auto [u, v, cap] : edges)
        if ((mask >> u & 1) && !(mask >> v & 1)) cut += cap;
      want = min(want, cut);
    }
    assert(g.flow(0, n - 1) == want);
    assert(g.flow(0, n - 1) == 0);
    auto cut = g.min_cut(0);
    assert(cut[0] && !cut[n - 1]);
    long long capacity = 0;
    vector<long long> balance(n);
    auto got = g.edges();
    assert(got.size() == edges.size());
    for (int i = 0; i < (int)got.size(); i++) {
      auto e = got[i];
      auto [u, v, cap] = edges[i];
      assert(e.from == u && e.to == v && e.cap == cap);
      assert(0 <= e.flow && e.flow <= cap);
      balance[u] -= e.flow, balance[v] += e.flow;
      if (cut[u] && !cut[v]) capacity += cap;
    }
    assert(capacity == want && balance[0] == -want && balance[n - 1] == want);
    for (int v = 1; v + 1 < n; v++) assert(balance[v] == 0);
  }
  int a, b;
  in(a, b);
  out(a + b);
}
