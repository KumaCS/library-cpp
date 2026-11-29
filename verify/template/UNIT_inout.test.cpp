#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"

#include "template/template.hpp"

int main() {
  {
    i128 max = (i128)((u128(1) << 127) - 1), min = -max - 1;
    istringstream iss(" \t0 000 -0 1 -1 18446744073709551616 -18446744073709551616 "
                      "170141183460469231731687303715884105727 -170141183460469231731687303715884105728");
    for (i128 expected : {i128(0), i128(0), i128(0), i128(1), i128(-1), i128(1) << 64, -(i128(1) << 64), max, min}) {
      i128 x = 42;
      iss >> x;
      assert(!iss.fail() && x == expected);
    }
    assert(iss.eof());
  }
  {
    istringstream iss("0 000 1 18446744073709551616 170141183460469231731687303715884105728 "
                      "340282366920938463463374607431768211455");
    for (u128 expected : {u128(0), u128(0), u128(1), u128(1) << 64, u128(1) << 127, ~u128(0)}) {
      u128 x = 42;
      iss >> x;
      assert(!iss.fail() && x == expected);
    }
    assert(iss.eof());
  }
  {
    istringstream iss("-18446744073709551616 340282366920938463463374607431768211455 10 -20 30 40");
    auto* cin_buf = cin.rdbuf(iss.rdbuf());
    i128 x;
    u128 y;
    vector<i128> a(2);
    array<u128, 2> b;
    in(x, y, a, b);
    cin.rdbuf(cin_buf);
    cin.clear();
    assert(x == -(i128(1) << 64) && y == ~u128(0));
    assert(a == vector<i128>({10, -20}));
    assert((b == array<u128, 2>{30, 40}));
  }
  {
    ostringstream oss;
    oss << array<int, 3>{1, 2, 3};
    assert(oss.str() == "1 2 3");
  }
  {
    ostringstream oss;
    oss << array<int, 0>{};
    assert(oss.str().empty());
  }
  {
    ostringstream oss;
    oss << vector<array<int, 2>>{{1, 2}, {3, 4}};
    assert(oss.str() == "1 2 3 4");
  }
  {
    ostringstream oss;
    oss << array<vector<int>, 2>{{{1, 2}, {3, 4}}};
    assert(oss.str() == "1 2 3 4");
  }
  {
    ostringstream oss;
    auto* cerr_buf = cerr.rdbuf(oss.rdbuf());
    array<int, 3> a{1, 2, 3};
    _show(0, "a", a);
    cerr.rdbuf(cerr_buf);
    assert(oss.str() == "a:1 2 3 \n");
  }
  {
    istringstream iss("10 20 30 1 2 3 4 5 6 7");
    auto* cin_buf = cin.rdbuf(iss.rdbuf());
    auto x = IO::read<int>();
    auto p = IO::read<pair<int, int>>();
    auto v = IO::read<vector<int>>(3);
    vector<int> a(2), b(2);
    in_zip(2, a, b);
    vector<int> empty;
    in_zip(0, empty);
    cin.rdbuf(cin_buf);
    cin.clear();
    assert(x == 10);
    assert(p == make_pair(20, 30));
    assert(v == vector<int>({1, 2, 3}));
    assert(a == vector<int>({4, 6}));
    assert(b == vector<int>({5, 7}));
  }

  int a, b;
  in(a, b);
  out(a + b);
}
