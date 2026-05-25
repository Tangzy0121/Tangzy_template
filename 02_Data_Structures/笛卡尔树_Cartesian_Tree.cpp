// 笛卡尔树 (Cartesian Tree)
// Category: 数据结构 (Data Structures)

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
