// ============================================================
// Category: 数学 (Mathematics)
// Template: 组合数学 (Combinatorics) - 组合数模板 (Combination Template)
// Description: \begin{enumerate} \item 注意： 该模板依赖前文定义的 ModInt (Z)。 \item 动态取模警告： 如果涉及卢卡斯定理（Lucas Theorem）且模数是动态变化的，建议在 solve() 函数内部定义 Comb 实例。这是因为如果全局定义，且前一个测试点的模数大于当前测试点，预处理的数组大小和内容会因逆元失效或溢出逻辑导致 RE。 \end{enumerate} 
// ============================================================

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using f32 = double;
using u32 = uint32_t;
using i64 = int64_t;
using u64 = uint64_t;
using f64 = double;
using f80 = long double;
using f128 = __float128;
using i128 = __int128_t;
using u128 = __uint128_t;

using namespace std;


struct Comb {
  int n;
  vector<Z> _fac;
  vector<Z> _invfac;
  vector<Z> _inv;

  Comb() : n{0}, _fac{1}, _invfac{1}, _inv{0} {}
  Comb(int n) : Comb() {
    init(n);
  }

  void init(int m) {
    if (m <= n) return;
    _fac.resize(m + 1);
    _invfac.resize(m + 1);
    _inv.resize(m + 1);

    for (int i = n + 1; i <= m; i++) {
      _fac[i] = _fac[i - 1] * i;
    }
    _invfac[m] = _fac[m].inv();
    for (int i = m; i > n; i--) {
      _invfac[i - 1] = _invfac[i] * i;
      _inv[i] = _invfac[i] * _fac[i - 1];
    }
    n = m;
  }

  Z fac(int m) {
    if (m > n) init(2 * m);
    return _fac[m];
  }
  Z invfac(int m) {
    if (m > n) init(2 * m);
    return _invfac[m];
  }
  Z inv(int m) {
    if (m > n) init(2 * m);
    return _inv[m];
  }
  Z binom(int n, int m) {
    if (n < m || m < 0) return 0;
    return fac(n) * invfac(m) * invfac(n - m);
  }
} comb;
