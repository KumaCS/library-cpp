#pragma once

// min
// (root, nodes), root = -1 if empty
// node: (parent, left, right)
template <class T>
pair<int, vector<array<int, 3>>> CartesianTree(const vector<T>& v) {
  int root = v.empty() ? -1 : 0;
  vector<array<int, 3>> nodes(v.size(), {-1, -1, -1});
  vector<int> st(v.size(), 0);
  int top = 0;
  for (int i = 1; i < v.size(); ++i) {
    if (v[st[top]] > v[i]) {
      while (top >= 1 && v[st[top - 1]] > v[i]) --top;
      nodes[nodes[i][1] = st[top]][0] = i;
      (top == 0 ? root : nodes[nodes[i][0] = st[top - 1]][2]) = i;
      st[top] = i;
    } else {
      nodes[nodes[i][0] = st[top]][2] = i;
      st[++top] = i;
    }
  }
  return {root, nodes};
}

vector<pair<int, int>> CartesianTreeToMinRange(int root, const vector<array<int, 3>>& nodes) {
  const int n = nodes.size();
  vector<pair<int, int>> lrs(n, {-1, -1});
  vector<int> qu;
  qu.reserve(n);
  int k = 0;
  qu.push_back(root);
  lrs[root] = {0, n};
  while (k < qu.size()) {
    int x = qu[k++];
    auto [_, l, r] = nodes[x];
    if (l != -1) {
      lrs[l] = {lrs[x].first, x};
      qu.push_back(l);
    }
    if (r != -1) {
      lrs[r] = {x + 1, lrs[x].second};
      qu.push_back(r);
    }
  }
  return lrs;
}