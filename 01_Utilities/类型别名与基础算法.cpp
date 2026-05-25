// ============================================================
// Category: 杂类 (Utilities)
// Template: 类型别名与基础算法
// Description: 类型别名与基础算法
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


template <typename T> using MinHeap = priority_queue<T, vector<T>, greater<T>>;
template <typename T> using MaxHeap = priority_queue<T, vector<T>>;

template<typename T>
int lis(const vector<T>& a) {
  vector<T> u;
  for (const T& x : a) {
    auto it = lower_bound(u.begin(), u.end(), x);
    if (it == u.end()) u.push_back(x);
    else *it = x;
  }
  return (int)u.size();
}
