// CDQ 分治 — 三维偏序
// 例题: 洛谷 P3810 陌上花开
// n 个元素, 每个有属性 (a,b,c), 对每个 i 求满足 a_j<=a_i, b_j<=b_i, c_j<=c_i 的 j 的个数 (含自己)
// O(n log^2 n), 依赖 Fenwick
// Category: 数据结构 (Data Structures)

#include "树状数组_Fenwick_Tree_BIT_-_基础树状数组_1D.cpp"

struct Event { int a, b, c, w, ans; };
void cdq(vector<Event> &e, int l, int r, Fenwick<int> &bit) {
  if (l >= r) return;
  int mid = (l + r) >> 1;
  cdq(e, l, mid, bit); cdq(e, mid + 1, r, bit);
  // 合并: 左区间贡献给右区间
  int i = l;
  for (int j = mid + 1; j <= r; j++) {
    while (i <= mid && e[i].b <= e[j].b) {
      bit.add(e[i].c, e[i].w);
      i++;
    }
    e[j].ans += bit.sum(e[j].c + 1); // sum[0, c]
  }
  // 清理
  for (int k = l; k < i; k++) bit.add(e[k].c, -e[k].w);
  // 按 b 归并
  inplace_merge(e.begin() + l, e.begin() + mid + 1, e.begin() + r + 1,
    [](auto &x, auto &y) { return x.b < y.b; });
}
// 使用:
// 1. 按 a 排序, 合并相同 (a,b,c) 的元素 (记次数 w)
// 2. cdq(e, 0, n-1, bit)
// 3. ans[e[i].id] = e[i].ans + e[i].w - 1
