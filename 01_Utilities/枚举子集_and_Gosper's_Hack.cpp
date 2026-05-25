// ============================================================
// Category: 杂类 (Utilities)
// Template: 枚举子集 \& Gosper's Hack
// Description: O(3) 枚举子集的子集; Gosper's Hack O(subsets) 枚举大小为 k 的子集。 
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


// 枚举 mask 的所有非空子集 (降序)
for (int sub = mask; sub; sub = (sub - 1) & mask) { /* use sub */ }

// Gosper's Hack: 枚举 n 元素中恰好 k 个为 1 的所有 bitmask
for (int mask = (1 << k) - 1; mask < (1 << n); ) {
  // use mask
  int c = mask & -mask, r = mask + c;
  mask = (((r ^ mask) >> 2) / c) | r;
}
