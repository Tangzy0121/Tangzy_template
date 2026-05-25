// 状态压缩 DP (Bitmask DP)
// Category: 07_DP

using i64 = long long;

// TSP / 哈密顿路径: dp[mask][last] = min cost to visit mask ending at last
void tsp(int n, const vector<vector<int>> &cost) {
  const int INF = 1e9;
  vector<vector<int>> dp(1 << n, vector<int>(n, INF));
  for (int i = 0; i < n; i++) dp[1 << i][i] = 0;
  for (int mask = 1; mask < (1 << n); mask++)
    for (int last = 0; last < n; last++) if (mask >> last & 1)
      for (int nxt = 0; nxt < n; nxt++) if (!(mask >> nxt & 1))
        dp[mask | 1 << nxt][nxt] = min(dp[mask | 1 << nxt][nxt],
                                       dp[mask][last] + cost[last][nxt]);
}

// 子集枚举 DP: dp[mask] 由 dp[mask的子集] 转移
// for (int sub = mask; sub; sub = (sub - 1) & mask)
//   dp[mask] = min(dp[mask], dp[sub] + dp[mask ^ sub]);

// 轮廓线 DP (插头 DP 基础):
// dp[pos][mask] = n*m 网格, mask 保存当前"轮廓线"状态 (m+1 个位置)
// 应用: 骨牌覆盖, 哈密顿回路

// 状压 DP 常用技巧:
// - 高位前缀和 SOS DP (参考 03_Math/高维前缀和_SOS_DP)
// - 容斥: sum_{mask} (-1)^{|mask|} ...
// - 折半搜索: 将 n 分成两半, 分别枚举, 然后合并
