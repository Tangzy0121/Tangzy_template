// 插头 DP (Plug DP) — 网格哈密顿回路 / 骨牌覆盖
// 例题: 洛谷 P5056 插头DP模板
// n*m 棋盘 (有障碍), 求哈密顿回路的方案数
// 使用轮廓线 + 最小表示法 / 括号表示法编码插头状态
// 复杂度 O(n*m*3^m) 或 O(n*m*Catalan(m))
// Category: 07_DP

using i64 = long long;

// 括号表示法: 每个插头用 0(无),1(左括号),2(右括号) 表示
// 状态压成 4 进制 (2 bits per position)
i64 plug_dp(int n, int m, const vector<string> &grid) {
  // 找到最后一个非障碍格 (回路终点)
  int end_x = -1, end_y = -1;
  for (int i = n - 1; i >= 0 && end_x == -1; i--)
    for (int j = m - 1; j >= 0 && end_x == -1; j--)
      if (grid[i][j] == '.') end_x = i, end_y = j;

  unordered_map<int, i64> dp[2]; // 滚动: 状态→方案数
  int cur = 0; dp[cur][0] = 1;

  for (int i = 0; i < n; i++) {
    // 行间转移: 左移一位插头 (m → m+1, 新列无插头)
    unordered_map<int, i64> nxt;
    for (auto [mask, val] : dp[cur])
      if (!(mask >> (2 * m))) // 最高位 (第m位) 必须是0
        nxt[mask] = val; // mask不变 (因为轮廓线多了一位0在最高位)
    // 实际上轮廓线有 m+1 个位置, 行转移时 shift
    // TODO: 完整的括号表示法插头DP实现
    // 核心: 对于每个格子 (i,j) 根据 grid[i][j] 和 左右插头状态转移
    // 左插头 = (mask >> (2*j)) & 3, 上插头 = (mask >> (2*(j+1))) & 3
    // 根据是否有障碍、插头组合情况决定新状态
  }
  return dp[cur][0]; // 回路终点: mask=0
}
// 详细实现较复杂, 需要处理: 独立插头的创建/合并/分裂
// 关键转移: 左+上插头 → 新左+新上
// (0,0): 可以新建 (1,2) 或保持 (0,0)
// (1,0) or (0,1): 延续到右 或 下
// (1,1): 找到配对的右括号变为左括号
// (2,2): 同理
// (2,1): 正常闭合
// (1,2): 只允许在最后一格 (形成回路)
