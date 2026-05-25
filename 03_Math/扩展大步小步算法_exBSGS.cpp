// 扩展 BSGS (exBSGS) — 离散对数 (模非质数)
// 求解 a^x = b (mod m), 其中 m 可以是合数
// 如果无解返回 -1
// Category: 03_Math

using i64 = long long;

i64 qpow(i64 a, i64 b, i64 mod) {
  i64 res = 1; a %= mod;
  for (; b; b >>= 1, a = (i128)a * a % mod)
    if (b & 1) res = (i128)res * a % mod;
  return res;
}

i64 exgcd(i64 a, i64 b, i64 &x, i64 &y) {
  if (!b) { x = 1, y = 0; return a; }
  i64 g = exgcd(b, a % b, y, x);
  y -= a / b * x;
  return g;
}

i64 inv(i64 a, i64 m) {
  i64 x, y; exgcd(a, m, x, y);
  return (x % m + m) % m;
}

i64 exBSGS(i64 a, i64 b, i64 m) {
  a %= m; b %= m;
  if (b == 1 || m == 1) return 0;
  i64 g, k = 0, mul = 1;
  while ((g = __gcd(a, m)) > 1) {
    if (b % g) return -1;
    m /= g; b /= g;
    mul = (i128)mul * (a / g) % m;
    k++;
    if (mul == b) return k;
  }
  // BSGS 部分
  i64 t = sqrt(m) + 1;
  unordered_map<i64, i64> mp;
  i64 cur = b;
  for (i64 i = 0; i <= t; i++) {
    mp[cur] = i;
    cur = (i128)cur * a % m;
  }
  i64 at = qpow(a, t, m);
  cur = mul;
  for (i64 i = 1; i <= t; i++) {
    cur = (i128)cur * at % m;
    if (mp.count(cur)) return i * t - mp[cur] + k;
  }
  return -1;
}
