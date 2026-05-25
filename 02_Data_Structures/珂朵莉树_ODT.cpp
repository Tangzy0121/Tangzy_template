// ============================================================
// Category: 数据结构 (Data Structures)
// Template: 珂朵莉树 (ODT)
// Description: 珂朵莉树 (ODT)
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


struct ODT {
  using i64 = long long;
  // <pos_type, value_type>
  map<int, i64> M;
  // 分裂成[1, p)[p, +inf)，返回后者迭代器
  auto split(int p) {
    auto it = prev(M.upper_bound(p));
    return M.insert(it, make_pair(p, it->second));
  }
  // 区间赋值
  void assign(int l, int r, int v) {
    auto it = split(l);
    split(r + 1);
    while (it -> first != r + 1) {
      it = M.erase(it);
    }
    M[l] = v;
  }
  // 执行操作
  // void perform(int l, int r) {
    //   auto it = split(l);
    //   split(r + 1);
    //   while (it -> first != r + 1) {
      //     // DO something...
      //     it = next(it);
    //   }
  // }
};
