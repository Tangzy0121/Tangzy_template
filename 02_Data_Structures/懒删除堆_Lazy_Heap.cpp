// ============================================================
// Category: 数据结构 (Data Structures)
// Template: 懒删除堆 (Lazy Heap)
// Description: 懒删除堆 (Lazy Heap)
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


template<class T, class Cmp = less<T>>
struct LazyHeap {
  priority_queue<T, vector<T>, Cmp> pq;
  unordered_map<T, int> lazy;
  int sz = 0;
  void push(T x) {
    if (lazy.count(x) && lazy[x] > 0) lazy[x]--;
    else pq.push(x);
    sz++;
  }
  void remove(T x) { lazy[x]++; sz--; }
  void clean() {
    while (!pq.empty() && lazy.count(pq.top()) && lazy[pq.top()] > 0) {
      lazy[pq.top()]--;
      pq.pop();
    }
  }
  T top() { clean(); return pq.top(); }
  void pop() { clean(); sz--; pq.pop(); }
  bool empty() { return sz == 0; }
  int size() { return sz; }
};

// 带和跟踪的版本 (用于对顶堆求距离和)
template<class T, class Cmp = less<T>>
struct LazyHeapSum {
  priority_queue<T, vector<T>, Cmp> pq;
  unordered_map<T, int> lazy;
  int sz = 0; T sum = 0;
  void push(T x) { if (lazy.count(x) && lazy[x] > 0) lazy[x]--; else pq.push(x); sz++; sum += x; }
  void remove(T x) { lazy[x]++; sz--; sum -= x; }
  void clean() { while (!pq.empty() && lazy.count(pq.top()) && lazy[pq.top()] > 0) { lazy[pq.top()]--; pq.pop(); } }
  T top() { clean(); return pq.top(); }
  void pop() { clean(); sz--; sum -= pq.top(); pq.pop(); }
  void pushPop(T x) { if (sz && pq.top() < x ^ is_same_v<Cmp, greater<T>>) { sum += x - pq.top(); T v = pq.top(); pq.pop(); pq.push(x); x = v; } push(x); }
  bool empty() { return sz == 0; }
};
