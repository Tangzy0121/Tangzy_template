// 中国剩余定理 (CRT + exCRT)
// Category: 数学 (Mathematics)

// exCRT: 合并 x = r1 (mod m1) 和 x = r2 (mod m2)
pair<i64, i64> merge_crt(i64 r1, i64 m1, i64 r2, i64 m2) {
  auto [x, y, g] = exgcd(m1, m2);
  if ((r2 - r1) % g) return {-1, -1}; // 无解
  i64 lcm = m1 / g * m2;
  i64 t = (__int128)(r2 - r1) / g * x % (m2 / g);
  i64 r = (r1 + (__int128)m1 * t) % lcm;
  if (r < 0) r += lcm;
  return {r, lcm};
}
// 批量: 逐个合并, 返回 {true, a, m} 或 {false, 0, 0}
