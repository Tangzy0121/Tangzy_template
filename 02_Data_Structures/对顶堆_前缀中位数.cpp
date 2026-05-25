// ============================================================
// Category: 数据结构 (Data Structures)
// Template: 对顶堆 (前缀中位数)
// Description: 对顶堆 (前缀中位数)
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
struct MedianHeap {
  priority_queue<T> left;                  // 大根堆 (较小的一半)
  priority_queue<T, vector<T>, greater<T>> right; // 小根堆 (较大的一半)
  void insert(T x) {
    if (left.empty() || x <= left.top()) left.push(x);
    else right.push(x);
    if (left.size() > right.size() + 1) {
      right.push(left.top());
      left.pop();
    }
    else if (right.size() > left.size()) {
      left.push(right.top());
      right.pop();
    }
  }
  T median() { return left.top(); } // 偶数个时返回左中位数
};
