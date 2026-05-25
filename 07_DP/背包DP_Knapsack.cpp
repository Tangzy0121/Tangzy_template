// 背包 DP (Knapsack)
// Category: 07_DP

// 0/1 背包: dp[j] = max(dp[j], dp[j-w] + v)  (逆序)
// 完全背包: dp[j] = max(dp[j], dp[j-w] + v)  (正序)

// 多重背包 (单调队列优化, O(nm))
// 每件物品: 重量 w, 价值 v, 数量 c
void multi_knap(int n, int m) {
  vector<int> dp(m + 1);
  for (int i = 0; i < n; i++) {
    int w, v, c; cin >> w >> v >> c;
    if (c * w >= m) { // 完全背包
      for (int j = w; j <= m; j++) dp[j] = max(dp[j], dp[j - w] + v);
    } else {
      for (int r = 0; r < w; r++) {
        deque<pair<int, int>> q; // {val, idx}
        for (int j = r, k = 0; j <= m; j += w, k++) {
          int cur = dp[j] - k * v;
          while (!q.empty() && q.back().first <= cur) q.pop_back();
          q.emplace_back(cur, k);
          while (q.front().second < k - c) q.pop_front();
          dp[j] = q.front().first + k * v;
        }
      }
    }
  }
}

// 分组背包: 每组最多选一个, 先枚举容量再枚举组内物品
// 依赖背包: 选子必须先选父, 树形DP + 背包合并
// 超大容量背包: 当 w 很小时按价值 DP: dp[v] = min weight to achieve value v
