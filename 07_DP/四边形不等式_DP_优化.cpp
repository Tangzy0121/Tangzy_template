// 四边形不等式优化 (Quadrangle Inequality DP)
// 区间 DP 优化: 若 w 满足四边形不等式 (w(a,c)+w(b,d) <= w(a,d)+w(b,c), a<=b<=c<=d)
// 且满足单调性 (w(b,c) <= w(a,d)), 则 dp 的最优决策点 opt[l][r] 关于区间单调
// opt[l][r-1] <= opt[l][r] <= opt[l+1][r]
// 复杂度从 O(n^3) 降到 O(n^2)
// Category: 07_DP

using i64 = long long;

// 模板: dp[l][r] = min_{l<=k<r} { dp[l][k] + dp[k+1][r] + w(l,r) }
i64 range_dp(int n) {
  const i64 INF = 1e18;
  vector<vector<i64>> dp(n, vector<i64>(n, INF));
  vector<vector<int>> opt(n, vector<int>(n));
  for (int i = 0; i < n; i++) {
    dp[i][i] = 0; // 初始值
    opt[i][i] = i;
  }
  // TODO: 实现 w(l, r) 代价函数
  for (int len = 2; len <= n; len++) {
    for (int l = 0; l + len <= n; l++) {
      int r = l + len - 1;
      for (int k = opt[l][r - 1]; k <= min(r - 1, opt[l + 1][r]); k++) {
        i64 cur = dp[l][k] + dp[k + 1][r]; // + w(l, r)
        if (cur < dp[l][r]) dp[l][r] = cur, opt[l][r] = k;
      }
    }
  }
  return dp[0][n - 1];
}

// 另一个经典形式: dp[i] = min_{j<i} { dp[j] + w(j, i) }, 满足决策单调性
// 使用分治优化: solve(l, r, optL, optR)
// dp[mid] 的最优转移在 [optL, optR], 线性扫描后递归
