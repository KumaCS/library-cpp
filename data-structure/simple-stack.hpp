#pragma once

template <class T>
struct SimpleStack {
 private:
  vector<T> a;
  int p;

 public:
  SimpleStack() : p(0) {}
  SimpleStack(int n) : p(0) { a.resize(n); }
  void resize(int n) { a.resize(n); }
  int size() { return p; }
  bool empty() { return p == 0; }
  void push(const T& v) { a[p++] = v; }
  T& top() { return a[p - 1]; }
  void pop() { p--; }
  void clear() { p = 0; }
};
