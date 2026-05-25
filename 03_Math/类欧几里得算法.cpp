// 类欧几里得算法
// Category: 数学 (Mathematics)

// sum_{i=0}^n floor((a*i + b) / c)
i64 floor_sum(i64 a, i64 b, i64 c, i64 n) {
  i64 res = 0;
  if (a >= c) {
    res += (a / c) * n * (n + 1) / 2;
    a %= c;
  }
  if (b >= c) {
    res += (b / c) * (n + 1);
    b %= c;
  }
  i64 m = (a * n + b) / c;
  if (m == 0) return res;
  return res + n * m - floor_sum(c, c - b - 1, a, m - 1);
}
