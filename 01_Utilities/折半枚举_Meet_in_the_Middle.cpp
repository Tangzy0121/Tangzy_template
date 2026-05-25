// 折半枚举 (Meet in the Middle)
// 将 n 个物品分成两半 (n/2), 分别枚举所有子集, 然后合并
// 典型应用: 超大背包, 子集和计数
// Category: 杂类 (Utilities)

using i64 = long long;

// 例题: n 个物品 (w_i, v_i), 容量 W, 求最大总价值 (n ≤ 40)
// O(2^{n/2} * n) 代替 O(2^n)
i64 knap_meet_in_middle(const vector<pair<i64, i64>> &items, i64 W) {
  int n = items.size();
  int half = n / 2;
  // 前半枚举
  vector<pair<i64, i64>> A; // {weight, value}
  for (int mask = 0; mask < (1 << half); mask++) {
    i64 w = 0, v = 0;
    for (int i = 0; i < half; i++)
      if (mask >> i & 1) w += items[i].first, v += items[i].second;
    if (w <= W) A.emplace_back(w, v);
  }
  sort(A.begin(), A.end());
  // 单调优化: 对于更大的重量, 保留 max value
  vector<pair<i64, i64>> B;
  for (auto [w, v] : A) {
    while (!B.empty() && B.back().second >= v) B.pop_back();
    B.emplace_back(w, v);
  }
  // 后半枚举 + 二分
  i64 ans = 0;
  int rest = n - half;
  for (int mask = 0; mask < (1 << rest); mask++) {
    i64 w = 0, v = 0;
    for (int i = 0; i < rest; i++)
      if (mask >> i & 1) w += items[half + i].first, v += items[half + i].second;
    if (w <= W) {
      auto it = upper_bound(B.begin(), B.end(), make_pair(W - w, (i64)1e18));
      if (it != B.begin()) ans = max(ans, v + prev(it)->second);
    }
  }
  return ans;
}
