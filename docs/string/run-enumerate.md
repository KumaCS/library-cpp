!! TODO : 書き直す !!

文字列に含まれるすべての run を列挙する．

文字列 $s$ の半開区間 $[l,r)$ の最小周期を $p$ とする．
$r-l\geq 2p$ であり，$l=0$ または $s_{l-1}\neq s_{l-1+p}$，かつ $r=|s|$ または $s_r\neq s_{r-p}$ を満たすとき，$(l,r,p)$ を run と呼ぶ．

`RunEnumerate(s)` は，すべての run を `Run{l, r, p}` として返す．
返り値は $(l,r)$ の辞書順に並ぶ．

$n=|s|$ とする．
固定幅整数上で `RangeMinQuery` の block sparse table の段数を定数として扱い，時間計算量は $O(n)$，空間計算量は $O(n)$．
段数を $\log n$ として評価する場合，前処理を含む時間・空間計算量は $O(n\log n)$ となる．

## アルゴリズム

Kolpakov–Kucherov のアルゴリズムに従い，s-factorization を用いて run を Type 1 と Type 2 に分ける．

### s-factorization

$s=u_0u_1\dots u_{m-1}$，$k_i=|u_0u_1\dots u_{i-1}|$ とする．
$u_i$ は，$s[k_i:]$ の prefix のうち $s[0:k_i+|u_i|)$ に二つ以上出現する最長の文字列であり，そのような非空文字列がなければ $s[k_i]$ 一文字とする．

各 suffix $s[x:]$ について，開始位置が $x$ 未満である suffix との LCP の最大値と，その開始位置を suffix array，LCP array，RMQ，monotone stack で求める．
この最大値から各 $u_i$ の長さと，過去の出現位置 $q_i$ を得る．

### Type 1

$i\geq 1$ とし，$k=k_i$，$a=\min(k,2|u_{i-1}|+|u_i|)$，$b=|u_i|$，$t=s[k-a:k)$，$u=s[k:k+b)$ と置く．
境界 $t|u$ をまたぐ run のうち，$u$ 側に一周期が含まれるものを考える．

各 $1\leq p\leq b$ について，$R=\operatorname{lcp}(u,u[p:])$ および $L=\operatorname{lcs}(t,t\,u[:p])$ を求める．
$p=b$ では $R=0$ とする．
$L+R\geq p$ ならば，周期 $p$ の候補は $[k-L,k+p+R)$ である．

$t$ 側に一周期が含まれるものは，$t,u$ を反転して同様に求める．
$\bar t=\operatorname{rev}(t)$，$\bar u=\operatorname{rev}(u)$ とし，各 $1\leq p\leq a$ について $R=\operatorname{lcp}(\bar t,\bar t[p:])$ および $L=\operatorname{lcs}(\bar u,\bar u\,\bar t[:p])$ を求める．
$L+R\geq p$ ならば，反転前の候補は $[k-p-R,k+L)$ である．

これらの LCP と LCS は Z-algorithm でまとめて計算する．
候補 $[l,r)$ は，$l=0$ または $s_{l-1}\neq s_{l-1+p}$，かつ $r=n$ または $s_r\neq s_{r-p}$ を満たす場合だけ保存する．

同じ run が複数回生成されるため，右端 $r$ で bucket sort し，同じ $[l,r)$ について最小の $p$ だけを残す．
その後，開始位置 $l$ ごとの列 `runs[l]` に格納することで，各列を右端の昇順に保つ．

### 末尾で終わる run

原論文では文字列末尾に番兵を追加するが，本実装では末尾で終わる run を別に列挙する．

$z$ を $\operatorname{rev}(s)$ の Z-array とする．
各 $1\leq p\leq n/2$ について $z_p\geq p$ ならば，$[n-p-z_p,n)$ を周期 $p$ の候補に追加する．
この候補も Type 1 と同じ bucket で重複を除く．

### Type 2

Type 2 は，ある factor $u_i=s[k_i:k_i+|u_i|)$ の内部に含まれる run である．
$u_i$ の過去の出現を $s[q_i:q_i+|u_i|)$ とし，$d_i=k_i-q_i$ と置く．

各 $k_i<l<k_i+|u_i|$ について，`runs[l-d_i]` に含まれる run $[l-d_i,r)$ のうち $r<q_i+|u_i|$ を満たすものを取り，$[l,r+d_i)$ へ平行移動する．
`runs[l-d_i]` は右端の昇順なので，対象はその prefix となる．

factor を左から処理すると，コピー元には Type 1 と既に復元した Type 2 が格納されている．
各コピーは新しい run 一つに対応し，run の総数は $O(n)$ なので，Type 2 の列挙も全体で $O(n)$ 時間となる．

## 資料

- [R. Kolpakov and G. Kucherov. Finding Maximal Repetitions in a Word in Linear Time. 1999.](https://www.labri.fr/perso/vdelecro/critical_exponents/KolpakovKucherov-1999-FindingMaximalRepetitionsInAWordInLinearTime.pdf)
- [文字列の s-factorization](https://rsk0315.hatenablog.com/entry/2023/09/20/170016)
