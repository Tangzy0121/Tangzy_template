// LIS & LCS (最长上升/公共子序列)
// Category: 07_DP

// O(n log n) LIS 长度
int lis_len(const vector<int>& a) {
  vector<int> dp;
  for (int x : a) {
    auto it = lower_bound(dp.begin(), dp.end(), x);
    if (it == dp.end()) dp.push_back(x);
    else *it = x;
  }
  return dp.size();
}

// O(n log n) LIS 构造
vector<int> lis_construct(const vector<int>& a) {
  int n = a.size();
  vector<int> dp, pos(n), prev(n, -1);
  for (int i = 0; i < n; i++) {
    auto it = lower_bound(dp.begin(), dp.end(), a[i]);
    int idx = it - dp.begin();
    if (it == dp.end()) dp.push_back(a[i]);
    else *it = a[i];
    pos[idx] = i;
    if (idx > 0) prev[i] = pos[idx - 1];
  }
  vector<int> res(dp.size());
  for (int i = pos[dp.size() - 1], j = dp.size() - 1; i != -1; i = prev[i], j--)
    res[j] = a[i];
  return res;
}

// O(n log n) LNDS (最长非降子序列): 用 upper_bound 代替 lower_bound
// O(n log n) LDS: 将 a 取负或用 greater

// O(nm) LCS
string lcs(const string &a, const string &b) {
  int n = a.size(), m = b.size();
  vector<vector<int>> dp(n + 1, vector<int>(m + 1));
  for (int i = 1; i <= n; i++)
    for (int j = 1; j <= m; j++)
      dp[i][j] = (a[i-1] == b[j-1]) ? dp[i-1][j-1] + 1 : max(dp[i-1][j], dp[i][j-1]);
  // 回溯构造
  string res;
  for (int i = n, j = m; i && j; )
    if (a[i-1] == b[j-1]) res += a[--i], j--;
    else if (dp[i-1][j] > dp[i][j-1]) i--; else j--;
  reverse(res.begin(), res.end());
  return res;
}
