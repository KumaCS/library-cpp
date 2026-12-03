#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"

#include "template/template.hpp"
#include "string/aho-corasick.hpp"

// Library Checker's aho_corasick requires suffix links, which this API does not expose.
void check(const vector<string>& patterns, const string& text) {
  AhoCorasick<3> ac;
  for (int i = 0; i < (int)patterns.size(); i++) assert(ac.add(patterns[i]) == i);
  assert(ac.size() == (int)patterns.size());
  ac.build();
  auto count = ac.match(text);
  int total = 0;
  for (int i = 0; i < (int)patterns.size(); i++) {
    int want = 0;
    for (size_t j = 0; j + patterns[i].size() <= text.size(); j++)
      want += text.compare(j, patterns[i].size(), patterns[i]) == 0;
    auto it = count.find(i);
    assert((it == count.end() ? 0 : it->second) == want);
    total += want;
  }
  assert(ac.match_any(text) == total);
  int state = ac.get_root();
  for (size_t j = 0; j < text.size(); j++) {
    state = ac.move(state, text[j]);
    assert(0 <= state && state < ac.node_size());
    vector<int> want;
    for (int i = 0; i < (int)patterns.size(); i++) {
      size_t len = patterns[i].size();
      if (len <= j + 1 && text.compare(j + 1 - len, len, patterns[i]) == 0) want.push_back(i);
    }
    assert(ac.accept(state) == want);
  }
}

int main() {
  check({}, "abacaba");
  check({"a", "a", "aa", "aaa", "ba", "aba"}, "aaaaababa");
  check({"a", "ab"}, "");
  mt19937 rng(1234567);
  for (int tc = 0; tc < 1000; tc++) {
    vector<string> patterns(rng() % 15);
    for (auto& s : patterns)
      for (int i = 0, n = 1 + rng() % 8; i < n; i++) s += 'a' + rng() % 3;
    string text;
    for (int i = 0, n = rng() % 100; i < n; i++) text += 'a' + rng() % 3;
    check(patterns, text);
  }
  int a, b;
  in(a, b);
  out(a + b);
}
