// 0-1 分数规划 (Binary Search on Fraction)
// 最大化 sum(ai*xi) / sum(bi*xi), xi ∈ {0,1}, 选恰好 k 个
// 二分 mid: 检查 sum(ai - mid*bi) >= 0 即可
// Category: 杂类 (Utilities)

using f64 = double;

// 通用框架: n 个物品选 k 个, 最大化 (sum a) / (sum b)
// 也可用 WQS 二分 (不需要恰好 k 时直接贪心)
f64 frac_planning(const vector<pair<f64, f64>> &items, int k) {
  int n = items.size();
  auto check = [&](f64 mid) -> bool {
    vector<f64> vals(n);
    for (int i = 0; i < n; i++)
      vals[i] = items[i].first - mid * items[i].second;
    sort(vals.rbegin(), vals.rend());
    f64 sum = 0;
    for (int i = 0; i < k; i++) sum += vals[i];
    return sum >= 0;
  };
  f64 l = 0, r = 1e9;
  for (int iter = 0; iter < 60; iter++) {
    f64 mid = (l + r) / 2;
    if (check(mid)) l = mid; else r = mid;
  }
  return l;
}

// 分数规划 + WQS 二分: 选任意多个, 最大化 (sum a) / (sum b) - λ * count
// 即最大化 sum(ai - mid*bi - λ), 直接贪心选 >0 的
