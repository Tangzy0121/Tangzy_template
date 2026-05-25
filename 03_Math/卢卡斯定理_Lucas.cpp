// 卢卡斯定理 (Lucas)
// Category: 数学 (Mathematics)

template<typename Z>
Z lucas(i64 n, i64 m, int p) {
  if (m == 0) return Z(1);
  return lucas<Z>(n / p, m / p, p) * comb.binom(n % p, m % p);
}
