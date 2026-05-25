// ============================================================
// Category: 图论 (Graph Theory)
// Template: 整体二分 (Parallel Binary Search)
// Description: 离线同时对多个询问二分答案, 每次把所有询问按 mid 分成左右两组, 适合"第 k 小"类问题。 配合 BIT：O((n+q) log n log V)。 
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


// 框架: solve(l, r, vector of queries)
// 1. 若 l==r, 这批询问答案都是 l
// 2. mid = (l+r)/2, 把 [l,mid] 的修改加进 BIT
// 3. 每个询问 check mid 是否足够→ split into left/right groups
// 4. 撤销 BIT, 递归左组和右组
void parallel_bs(int l, int r, vector<Query> &qs) {
  if (qs.empty()) return;
  if (l == r) {
    for (auto &q : qs) ans[q.id] = l;
    return;
  }
  int mid = (l + r) >> 1; vector<Query> left, right;
  // add modifications [l, mid]
  for (auto &q : qs) {
    if (q.check(mid)) left.push_back(q);
    else right.push_back(q);
  }
  // rollback modifications
  parallel_bs(l, mid, left); parallel_bs(mid + 1, r, right);
}
