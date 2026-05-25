// ============================================================
// Category: 数据结构 (Data Structures)
// Template: 笛卡尔树 (Cartesian Tree)
// Description: 笛卡尔树 (Cartesian Tree)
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


template<template<typename> typename Cmp = less, typename T>
tuple<vector<int>, vector<int>, int> build_cartesian_tree(vector<T> &w) {
  int n = w.size();
  vector<int> ls(n), rs(n), stk(n);
  int sz = 0;
  for (int i = 1; i < n; i++) {
    while (sz && Cmp<T>()(w[i], w[stk[sz]])) ls[i] = stk[sz--];
    if (sz) rs[stk[sz]] = i;
    stk[++sz] = i;
  }
  return {ls, rs, stk[1]};
}
