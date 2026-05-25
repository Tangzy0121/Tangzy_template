// 二次剩余 — Cipolla 算法
// 求解 x^2 = n (mod p), p 为奇素数
// 返回一个解 x, 另一个解为 p-x; 无解返回 -1
// Category: 03_Math

using i64 = long long;

i64 qpow(i64 a, i64 b, i64 mod) {
  i64 res = 1; a %= mod;
  for (; b; b >>= 1, a = (i128)a * a % mod)
    if (b & 1) res = (i128)res * a % mod;
  return res;
}

// 勒让德符号: (n/p) = n^{(p-1)/2} mod p
// 返回 1 表示有解, -1 无解, 0 表示 n ≡ 0 (mod p)

i64 cipolla(i64 n, i64 p) {
  if (n == 0) return 0;
  if (qpow(n, (p - 1) / 2, p) != 1) return -1; // 无解
  // 随机找 a 使得 a^2 - n 不是二次剩余
  i64 a;
  do { a = rand() % p; } while (qpow(((i128)a * a - n + p) % p, (p - 1) / 2, p) == 1);
  // 在扩域 F_p[sqrt(w)] 中计算 (a + sqrt(w))^{(p+1)/2}
  i64 w = ((i128)a * a - n + p) % p;
  auto mul = [&](pair<i64, i64> x, pair<i64, i64> y) {
    return make_pair(
      ((i128)x.first * y.first + (i128)x.second * y.second % p * w) % p,
      ((i128)x.first * y.second + (i128)x.second * y.first) % p
    );
  };
  pair<i64, i64> res = {1, 0}, base = {a, 1};
  i64 exp = (p + 1) / 2;
  for (; exp; exp >>= 1, base = mul(base, base))
    if (exp & 1) res = mul(res, base);
  return res.first; // 和 p - res.first 是两个解
}
