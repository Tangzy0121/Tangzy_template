// 佩尔方程 (Pell's Equation) & 连分数
// x^2 - D*y^2 = 1 的最小正整数解 (D 非完全平方数)
// 使用 sqrt(D) 的连分数展开
// Category: 03_Math

using i64 = long long;

// 求 sqrt(D) 的连分数周期并解佩尔方程
// 返回 {x1, y1} 为最小解
pair<i64, i64> pell(i64 D) {
  i64 a0 = sqrt(D);
  if (a0 * a0 == D) return {-1, -1}; // 完全平方, 无解
  i64 m = 0, d = 1, a = a0;
  i64 x1 = a0, y1 = 1;
  i64 x0 = 1, y0 = 0;
  // 连分数展开 [a0; a1, a2, ..., ak], 周期终止于 a = 2*a0
  while (a != 2 * a0) {
    i64 xn = a * x1 + x0, yn = a * y1 + y0;
    x0 = x1; y0 = y1; x1 = xn; y1 = yn;
    m = d * a - m;
    d = (D - m * m) / d;
    a = (a0 + m) / d;
  }
  // x1^2 - D * y1^2 = (-1)^{周期长度}
  i64 xx = a * x1 + x0, yy = a * y1 + y0;
  if (xx * xx - D * yy * yy == -1)
    return {xx * xx + D * yy * yy, 2 * xx * yy}; // (-1)^k 修正
  return {xx, yy};
}

// 所有解: x_n + y_n * sqrt(D) = (x_1 + y_1 * sqrt(D))^n
// 递推: x_{n+1} = x_1*x_n + D*y_1*y_n, y_{n+1} = x_1*y_n + y_1*x_n
