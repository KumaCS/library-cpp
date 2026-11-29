#define PROBLEM "https://judge.yosupo.jp/problem/discrete_logarithm_mod"

#include "template/template.hpp"
#include "math/discrete-log.hpp"

int main() {
  int T;
  in(T);
  while (T--) {
    long long X, Y, M;
    in(X, Y, M);
    out_opt(DiscreteLog(X, Y, M), -1);
  }
}
