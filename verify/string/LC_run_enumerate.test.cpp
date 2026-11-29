#define PROBLEM "https://judge.yosupo.jp/problem/runenumerate"

#include "template/template.hpp"
#include "string/run-enumerate.hpp"

int main() {
  string s;
  in(s);
  auto runs = RunEnumerate(s);
  vector<array<int, 3>> res;
  res.reserve(runs.size());
  for (auto [l, r, p] : runs) res.push_back({p, l, r});
  sort(ALL(res));
  out(res.size());
  for (auto run : res) out(run);
}