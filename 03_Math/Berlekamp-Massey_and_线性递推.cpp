// Berlekamp-Massey 算法 + Kitamasa 线性递推
// BM: 给定数列 a[0..n-1], 求最短线性递推式 C (C[0]=1)
// 即 sum_{i=0}^{k} C_i * a_{m - i} = 0 对所有 m >= k
// Kitamasa: 用递推式快速求 a[m], O(k^2 log m) 或 O(k log k log m) (NTT)
// Category: 03_Math

template<typename T>
vector<T> BM(const vector<T> &a) {
  vector<T> C{1}, B{1};
  T b = 1; int L = 0, m = 1;
  for (int i = 0; i < (int)a.size(); i++) {
    T d = a[i];
    for (int j = 1; j <= L; j++) d += C[j] * a[i - j];
    if (d == T(0)) { m++; continue; }
    auto tmp = C;
    T coef = d / b;
    if ((int)C.size() < (int)B.size() + m)
      C.resize(B.size() + m);
    for (int j = 0; j < (int)B.size(); j++)
      C[j + m] -= coef * B[j];
    if (2 * L <= i) {
      L = i + 1 - L;
      B = tmp; b = d; m = 1;
    } else { m++; }
  }
  return C; // C[0]=1, deg(C)=L
}

// 多项式取模求 m-th term: a[m] = sum_{i=1}^{k} C[i] * a[m-i]
// 使用 Bostan-Mori 或线性递推 + 多项式快速幂 O(k^2 log m)
template<typename T>
T kitamasa(vector<T> a, vector<T> C, i64 m) {
  if (m < (i64)a.size()) return a[m];
  int k = (int)C.size() - 1;
  // 多项式 mod x^k - sum C[i]*x^{k-i}: 用倍增+取模
  auto mul = [&](vector<T> &p, const vector<T> &q) {
    vector<T> r(p.size() + q.size() - 1);
    for (int i = 0; i < (int)p.size(); i++)
      for (int j = 0; j < (int)q.size(); j++)
        r[i + j] += p[i] * q[j];
    for (int i = (int)r.size() - 1; i >= k; i--) if (r[i] != T(0))
      for (int j = 1; j <= k; j++)
        r[i - j] += r[i] * C[j];
    r.resize(min((int)r.size(), k));
    return r;
  };
  vector<T> res = {T(1)}, base = {T(0), T(1)}; // base = x
  for (; m; m >>= 1, base = mul(base, base))
    if (m & 1) res = mul(res, base);
  T ans = 0;
  for (int i = 0; i < k; i++) ans += res[i] * a[i];
  return ans;
}
