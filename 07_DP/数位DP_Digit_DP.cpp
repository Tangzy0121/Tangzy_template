// 数位 DP (Digit DP)
// 框架: calc(n) 求 [0, n] 中满足条件的数的个数, 答案 = calc(R) - calc(L-1)
// Category: 07_DP

// 模板: 统计 [0, n] 中满足某性质的数
// f[pos][tight][...] = 方案数
// pos: 当前处理的位数, tight: 前 pos 位是否与 n 完全相同
using i64 = long long;

i64 digit_dp(i64 n) {
  if (n < 0) return 0;
  vector<int> digits;
  while (n) digits.push_back(n % 10), n /= 10;
  reverse(digits.begin(), digits.end());
  int m = digits.size();
  // dp[pos][tight][state] 记忆化
  vector<vector<vector<i64>>> dp(m, vector<vector<i64>>(2, vector<i64>(S, -1)));
  auto dfs = [&](auto &self, int pos, bool tight, int state) -> i64 {
    if (pos == m) return /* compute answer from state */ 1;
    auto &res = dp[pos][tight][state];
    if (res != -1) return res;
    res = 0;
    int limit = tight ? digits[pos] : 9;
    for (int d = 0; d <= limit; d++) {
      int nxt_state = state; // TODO: 根据具体问题计算新状态
      res += self(self, pos + 1, tight && (d == limit), nxt_state);
    }
    return res;
  };
  return dfs(dfs, 0, true, 0);
}

// 常用变体:
// - 数位和 / 数位乘积 / 数位出现次数
// - 相邻位约束 (如不能有连续的某数字)
// - 模运算约束 (如能被 k 整除)
// - 多进制: 将 n 分解为 B 进制, limit = tight ? digits[pos] : B-1
