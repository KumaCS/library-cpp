#define PROBLEM "https://judge.yosupo.jp/problem/chromatic_polynomial"

#include "template/template.hpp"
#include "graph/graph.hpp"
#include "graph/chromatic-polynomial.hpp"
#include "modint/modint.hpp"
using mint = ModInt<998244353>;

int main() {
  int n, m;
  in(n, m);
  GraphUnweighted g(n);
  rep(i, 0, m) {
    int u, v;
    in(u, v);
    g.add_edge(u, v);
  }
  out(ChromaticPolynomial<mint, 20>(g));
}
