// 数论分块 (整除分块 / Integer Division Block)
// 用于计算 sum_{i=1}^{n} f(floor(n/i)), 其中 floor(n/i) 只有 O(sqrt(n)) 种取值
// Category: 03_Math

using i64 = long long;

// 双指针: 对于给定的 n, 遍历 floor(n/l) 的每种取值
// 对于每个 l, r = n / (n / l)
// 此时所有 i in [l, r] 都有 floor(n/i) = floor(n/l)
void division_block(i64 n) {
  for (i64 l = 1, r; l <= n; l = r + 1) {
    r = n / (n / l);
    i64 val = n / l;
    // 区间 [l, r] 内的所有 floor(n/i) 都等于 val
    // 累加: sum += val * (r - l + 1);
  }
}

// 二维整除分块: min(n/(n/l), m/(m/l)) 取 min 作为 r
void division_block_2d(i64 n, i64 m) {
  for (i64 l = 1, r; l <= min(n, m); l = r + 1) {
    r = min(n / (n / l), m / (m / l));
    // [l, r] 内 floor(n/i) 和 floor(m/i) 均不变
  }
}

// 常用形式:
// sum_{i=1}^{n} floor(n/i) * i           → 利用等差数列求和
// sum_{i=1}^{n} mu(i) * floor(n/i)^2     → 需要 mu 前缀和 (杜教筛)
// sum_{i=1}^{n} phi(i) * floor(n/i)      → 需要 phi 前缀和
