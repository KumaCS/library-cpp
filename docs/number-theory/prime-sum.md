非負整数 $N$ 以下の素数の総和 $S(N)=\sum_{p\leq N,\,p\text{ prime}}p$ を求める．

- `PrimeSum::sum(N)`：$S(N)$ を `__int128_t` で返す．$N\lt2$ なら $0$．
- `PrimeSum::table(N)`：`pair<vector<int64_t>, vector<__int128_t>>` 型の `(xs, sums)` を返す．`sums[i]` は $S(xs[i])$．

`xs` は $\{\lfloor N/i\rfloor:1\leq i\leq N\}$ の元を昇順に並べた列．
$N=0$ では両方の配列が空になる．

Lucy DP により $O(N^{3/4}/\log N)$ 時間，$O(\sqrt N)$ 空間．
$N\leq10^{12}$ では除算を `double` で行い，それより大きい場合は整数除算を用いる．

## アルゴリズム

正整数 $x$ に対して $g(x)=x(x+1)/2-1$ で初期化する．
素数 $p\leq\sqrt N$ ごとに，$x\geq p^2$ を降順に処理し，$g(x)\gets g(x)-p\bigl(g(\lfloor x/p\rfloor)-g(p-1)\bigr)$ とする．
処理後の $g(x)$ が $S(x)$ となる．
