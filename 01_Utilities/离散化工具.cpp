// ============================================================
// Category: 杂类 (Utilities)
// Template: 离散化工具
// Description: 坐标压缩, 将原始值映射到 0..n-1 的连续下标。 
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


template<typename T>
vector<int> compress(vector<T> &a) {
  vector<T> vals = a;
  sort(vals.begin(), vals.end());
  vals.erase(unique(vals.begin(), vals.end()), vals.end());
  vector<int> res(a.size());
  for (int i = 0; i < (int)a.size(); i++)
  res[i] = lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin();
  return res;
}
