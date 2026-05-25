// 数论杂项 (Miscellaneous Number Theory) - 快速 GCD 与 扩展 GCD (Fast GCD & exGCD)
// Category: 数学 (Mathematics)

template<typename T>
T fastGcd(T a, T b) {
  if (a == 0 || b == 0) return a | b;
  T k = __builtin_ctzll(a | b);
  a >>= __builtin_ctzll(a);
  for (; b; b -= a) {
    b >>= __builtin_ctzll(b);
    if (a > b) swap(a, b);
  }
  return a << k;
}

template<typename T>
array<T, 3> exgcd(T a, T b) {
  if (b == 0) return {1, 0, a};
  auto [x, y, g] = exgcd(b, a % b);
  return {y, x - a / b * y, g};
}

template<typename T>
T invGcd(T a, T n) {
  return (exgcd(a, n)[0] + n) % n;
}
