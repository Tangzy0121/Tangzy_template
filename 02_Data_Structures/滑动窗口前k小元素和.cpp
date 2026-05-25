// 滑动窗口前 k 小元素和
// 长度为 n 的数组, 大小为 m 的滑动窗口, 求每个窗口中最小的 k 个元素之和
// 方法: 两个对顶 multiset (维护窗口内前k小和其余)
// Category: 数据结构 (Data Structures)

using i64 = long long;

struct SlidingTopK {
  int k, m; i64 sum = 0;
  multiset<int> small, big; // small: 前k小 (至多k个)
  // big 中存其余 m - k 个大元素

  SlidingTopK(int k_, int window_sz) : k(k_), m(window_sz) {}

  void add(int x) {
    small.insert(x); sum += x;
    if ((int)small.size() > k) {
      auto it = prev(small.end());
      sum -= *it; big.insert(*it); small.erase(it);
    }
  }
  void remove(int x) {
    if (big.count(x)) { big.erase(big.find(x)); return; }
    small.erase(small.find(x)); sum -= x;
    if (!big.empty() && (int)small.size() < k) {
      auto it = big.begin();
      sum += *it; small.insert(*it); big.erase(it);
    }
  }
  i64 query() { return sum; }
};

// 滑动窗口用: 维护大小为 m 的窗口
vector<i64> sliding_topk_sum(const vector<int> &a, int m, int k) {
  SlidingTopK stk(k, m);
  vector<i64> ans;
  for (int i = 0; i < (int)a.size(); i++) {
    stk.add(a[i]);
    if (i >= m) stk.remove(a[i - m]);
    if (i >= m - 1) ans.push_back(stk.query());
  }
  return ans;
}
