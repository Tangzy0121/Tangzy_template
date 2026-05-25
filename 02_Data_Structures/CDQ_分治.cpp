// ============================================================
// Category: 数据结构 (Data Structures)
// Template: CDQ 分治
// Description: 解决三维偏序等离线分治问题, O(n log n log V)。核心: 左半更新右半 + BIT 统计。 
// ============================================================

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using f32 = double;
using u32 = uint32_t;
using i64 = int64_t;
using u64 = uint64_t;
using f64 = double;
using f80 = long double;
using f128 = __float128;
using i128 = __int128_t;
using u128 = __uint128_t;

using namespace std;


// 三维偏序通用框架: 按 a 排序 -> CDQ(b) -> BIT(c)
// event = {a, b, c, type} type=1 查询 / 0 修改
void cdq(vector<Event> &e, int l, int r) {
  if (l >= r) return;
  int mid = (l + r) >> 1;
  cdq(e, l, mid); cdq(e, mid + 1, r);
  sort(e.begin() + l, e.begin() + mid + 1, [](auto &x, auto &y) { return x.b < y.b; });
  sort(e.begin() + mid + 1, e.begin() + r + 1, [](auto &x, auto &y) { return x.b < y.b; });
  int i = l;
  for (int j = mid + 1; j <= r; j++) {
    while (i <= mid && e[i].b <= e[j].b) {
      if (e[i].type == 0) bit.add(e[i].c, e[i].val);
      i++;
    }
    if (e[j].type == 1) ans[e[j].idx] += bit.sum(e[j].c);
  }
  for (int k = l; k < i; k++) if (e[k].type == 0) bit.add(e[k].c, -e[k].val);
}
