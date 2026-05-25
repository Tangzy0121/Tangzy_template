// ============================================================
// Category: 数据结构 (Data Structures)
// Template: 回滚莫队 (不删除莫队)
// Description: 当删除操作困难时, 只增不删, 按块回滚。复杂度仍是 O(n sqrt(q))。 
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


// 回滚莫队框架: 按左端点块内分组, 同块内右端点单调增
// 每个块内: 右端点只增 → left 临时扩展后回滚
// 适用于 max/min 等难撤销的统计类型
struct RollbackMo {
  int n, block; vector<tuple<int, int, int>> qs;
  RollbackMo(int n_, const vector<pair<int, int>> &queries) : n(n_), block(sqrt(n)+1) {
    for (int i = 0; i < (int)queries.size(); i++)
    qs.emplace_back(queries[i].first, queries[i].second, i);
  }
  template<typename Add, typename Rollback, typename Answer>
  vector<decltype(declval<Answer>()())> solve(Add &add, Rollback &rb, Answer &get) {
    sort(qs.begin(), qs.end(), [&](auto &a, auto &b) {
      int ba = get<0>(a)/block, bb = get<0>(b)/block;
      if (ba != bb) return ba < bb;
      return get<1>(a) < get<1>(b);
    });
    vector<decltype(get())> ans(qs.size());
    int last_block = -1, r = -1;
    for (auto [ql, qr, idx] : qs) {
      int cur_block = ql / block;
      if (cur_block != last_block) {
        // 重置, 新块右端点从块尾开始
        r = min(n - 1, (cur_block + 1) * block - 1);
        last_block = cur_block;
      }
      while (r < qr) add(++r);        // 右端点只增
      int saved = save_state();       // 保存状态
      for (int i = ql; i <= min(qr, (cur_block+1)*block-1); i++) add(i); // 左端临时扩展
      ans[idx] = get();
      rb(saved); // 回滚到保存点
    }
    return ans;
  }
};
