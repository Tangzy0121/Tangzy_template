// ============================================================
// Category: 数据结构 (Data Structures)
// Template: 聚合队列 (Queue with Aggregation)
// Description: 聚合队列 (Queue with Aggregation)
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


template<typename T, typename F>
struct AggQueue {
  vector<T> pref; vector<pair<T, T>> suf; F func;
  AggQueue(const F &f) : func(f) {}
  bool empty() { return pref.empty() && suf.empty(); }
  int size()  { return (int)pref.size() + (int)suf.size(); }
  void push(T t) {
    if (suf.empty()) suf.emplace_back(t, t);
    else suf.emplace_back(t, func(suf.back().second, t));
  }
  void pop() {
    if (!pref.empty()) {
      pref.pop_back();
      return;
    }
    assert(!suf.empty());
    if (suf.size() > 1) {
      pref.resize(suf.size() - 1);
      pref[0] = suf.back().first;
      for (int i = 1; i < (int)pref.size(); i++)
      pref[i] = func(suf[(int)suf.size() - 1 - i].first, pref[i - 1]);
    }
    suf.clear();
  }
  T get() {
    assert(!empty());
    if (pref.empty()) return suf.back().second;
    if (suf.empty()) return pref.back();
    return func(pref.back(), suf.back().second);
  }
};
