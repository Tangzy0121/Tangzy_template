// N 次剩余 — 求解 x^k = a (mod p), p 为素数
// 需要: 原根, exBSGS (离散对数)
// x = g^y, 则 g^{ky} = a, ky = ind(a) (mod p-1) → 解同余方程
// Category: 03_Math

using i64 = long long;

// 求解 k 次剩余: x^k = a (mod p), 返回一个解
// 无解返回 -1
i64 kth_residue(i64 k, i64 a, i64 p) {
  if (a == 0) return 0;
  i64 g = primitive_root(p); // 需要 primitive_root 函数 (来自原根_and_BSGS)
  i64 ind_a = BSGS(g, a, p); // 需要 BSGS (离散对数)
  i64 phi = p - 1;
  i64 d = __gcd(k, phi);
  if (ind_a % d != 0) return -1; // 无解
  i64 x, y;
  // 解 k*y = ind_a (mod phi), 先除 d
  i64 kk = k / d, mm = phi / d, bb = ind_a / d;
  exgcd(kk, mm, x, y);
  x = (x % mm + mm) % mm;
  x = x * bb % mm;
  return qpow(g, x, p);
}
// 所有 d 个解: x_i = x * g^{i * phi/d} (i = 0..d-1)
