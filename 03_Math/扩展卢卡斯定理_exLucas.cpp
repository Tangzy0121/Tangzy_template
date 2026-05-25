// 扩展卢卡斯定理 (exLucas)
// 计算 C(n,m) mod p, p 可以是任意模数 (不一定是质数)
// 将 p 分解为 p1^a1 * p2^a2 * ..., CRT 合并
// Category: 03_Math

using i64 = long long;

i64 qpow(i64 a, i64 b, i64 mod) {
  i64 r = 1; a %= mod;
  for (; b; b >>= 1, a = (i128)a * a % mod) if (b & 1) r = (i128)r * a % mod;
  return r;
}
i64 exgcd(i64 a, i64 b, i64 &x, i64 &y) {
  if (!b) { x = 1; y = 0; return a; }
  i64 g = exgcd(b, a % b, y, x); y -= a / b * x; return g;
}
i64 inv(i64 a, i64 mod) { i64 x, y; exgcd(a, mod, x, y); return (x % mod + mod) % mod; }

// 计算 n! mod p^k (去掉 p 因子) + p 的指数
i64 fac_mod_pk(i64 n, i64 p, i64 pk, i64 &e) {
  if (n == 0) return 1;
  i64 res = 1;
  // 完整周期
  for (i64 i = 2; i <= pk; i++) if (i % p) res = res * i % pk;
  res = qpow(res, n / pk, pk);
  // 剩余部分
  for (i64 i = 2; i <= n % pk; i++) if (i % p) res = res * i % pk;
  e += n / p;
  return res * fac_mod_pk(n / p, p, pk, e) % pk;
}

i64 binom_mod_pk(i64 n, i64 m, i64 p, i64 k) {
  i64 pk = 1; for (int i = 0; i < k; i++) pk *= p;
  if (m > n) return 0;
  i64 e1 = 0, e2 = 0, e3 = 0;
  i64 a1 = fac_mod_pk(n, p, pk, e1);
  i64 a2 = fac_mod_pk(m, p, pk, e2);
  i64 a3 = fac_mod_pk(n - m, p, pk, e3);
  i64 e = e1 - e2 - e3;
  if (e >= k) return 0;
  return a1 * inv(a2, pk) % pk * inv(a3, pk) % pk * qpow(p, e, pk) % pk;
}

i64 exLucas(i64 n, i64 m, i64 mod) {
  i64 tmp = mod, ans = 0;
  for (i64 p = 2; p * p <= tmp; p++) if (tmp % p == 0) {
    int k = 0; i64 pk = 1;
    while (tmp % p == 0) tmp /= p, k++, pk *= p;
    i64 a = binom_mod_pk(n, m, p, k);
    i64 M = mod / pk;
    ans = (ans + (i128)a * M % mod * inv(M, pk)) % mod;
  }
  if (tmp > 1) {
    i64 a = binom_mod_pk(n, m, tmp, 1);
    i64 M = mod / tmp;
    ans = (ans + (i128)a * M % mod * inv(M, tmp)) % mod;
  }
  return ans;
}
