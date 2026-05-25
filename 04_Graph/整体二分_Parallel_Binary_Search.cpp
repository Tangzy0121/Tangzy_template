// 整体二分 — 静态区间第 k 小
// 例题: 洛谷 P3834 可持久化线段树模板 (主席树)
// n 个数, m 次询问: 区间 [l, r) 中第 k (1-indexed) 小的数
// O((n+m) log V), 依赖 Fenwick
// Category: 图论 (Graph Theory)

#include "树状数组_Fenwick_Tree_BIT_-_基础树状数组_1D.cpp"

struct Event {
  int type; // 0: 修改(插入), 1: 询问
  int l, r, k, id; // 询问: [l,r) 第k小; 修改: l=pos, k=val
};

void parallel_bs(int l, int r, vector<Event> &es,
                 vector<int> &ans, Fenwick<int> &bit) {
  if (es.empty() || l > r) return;
  if (l == r) {
    for (auto &e : es) if (e.type == 1) ans[e.id] = l;
    return;
  }
  int mid = (l + r) >> 1;
  // 加入 [l, mid] 的修改
  for (auto &e : es)
    if (e.type == 0 && e.k <= mid) bit.add(e.l + 1, 1); // BIT add at pos

  // 分离询问
  vector<Event> left, right;
  for (auto &e : es) {
    if (e.type == 0) {
      if (e.k <= mid) left.push_back(e);
      else right.push_back(e);
    } else {
      int cnt = bit.sum(e.r) - bit.sum(e.l); // 区间内 <= mid 的个数
      if (cnt >= e.k) left.push_back(e);
      else e.k -= cnt, right.push_back(e);
    }
  }
  // 撤销修改
  for (auto &e : es)
    if (e.type == 0 && e.k <= mid) bit.add(e.l + 1, -1);

  parallel_bs(l, mid, left, ans, bit);
  parallel_bs(mid + 1, r, right, ans, bit);
}
// 使用:
// vector<Event> es;
// for (int i=0;i<n;i++) es.push_back({0, i, 0, a[i], -1}); // 修改放 [l, r] 内
// for (int i=0;i<m;i++) es.push_back({1, l, r, k, i});     // 询问
// parallel_bs(min_val, max_val, es, ans, bit);
