入力 $X,Y,M$ に対して $X^n \equiv Y\pmod{M}$ を満たす非負整数 $n$ が存在するか判定し，存在する場合は最小の $n$ を返す．

## アルゴリズム

### $\gcd(X,M)=1$ の場合

この場合には $\bmod{M}$ での $X$ の逆元 $X^{-1}$ が存在する．

Baby-step giant-step で解ける．
正整数 $B$ を固定し，$n=Bi+j\ (0\leq j\lt B)$ とおくと

$$X^n \equiv Y\pmod{M} \iff X^j \equiv Y(X^{-B})^i\pmod{M}$$

である．$X^0,X^1,\dots,X^{B-1}$ を前計算し，$i$ を $Bi\lt M$ の範囲で $0$ から順に試せばよい．

連想配列を用いれば計算量は $O(B\log B+M/B)$ 時間で，$B=\sqrt{\frac{M}{\log M}}$ とすれば $O(\sqrt{M\log M})$ 時間．

### 一般の場合

一般の場合には $\bmod{M}$ での $X$ の逆元が存在するとは限らない．

$g=\gcd(X,M),X=gX',M=gM'$ とおく．
$g=1$ の場合は解けているので，$g\geq 2$ の場合を考える．

$n=0$ が条件を満たすかの判定は簡単にできる．
$n\geq 1$ であるとき，$Y$ も $g$ の倍数でなくてはならない．
$Y=gY'$ とおくと以下が成り立つ．

$$
X^n \equiv Y\pmod{M}
\iff X'\cdot X^{n-1} \equiv Y'\pmod{M'}
\iff X^{n-1} \equiv Y'\cdot\operatorname*{inv}(X',M')\pmod{M'}
$$

従って $M$ がより小さいケースに帰着できた．

この方法で再帰的に計算しても解けるが，より改善できる．

素因数分解を考えると，$k$ を十分大きくとれば任意の $n\geq k$ について $\gcd(X^n,M)=\gcd(X^k,M)$ となる．
そのような $k$ について $g=\gcd(X^k,M)$ とおくと，$n\geq k$ であるとき $Y$ は $g$ の倍数で，

$$
X^n \equiv Y\pmod{M}
\iff X^{n-k} \equiv (Y/g)\cdot\operatorname*{inv}(X^k/g,M/g)\pmod{M/g}
$$

となる．
再度素因数分解を考えれば $\gcd(X^{n-k},M/g)=1$ であることがわかるため，$X,M$ が互いに素なケースに帰着できた．

$k$ は $\lfloor \log_2 M\rfloor$ とすれば十分．
$\gcd(X^k,M)$ の計算については，$n=0,\dots,k-1$ について確認する過程で $X^k\bmod M$ を計算し，それと $M$ の GCD をとればよい．