// 树状数组 (Fenwick Tree / BIT) - 区间修改区间查询 (1D Range BIT)
// Category: 数据结构 (Data Structures)
// 区间约定: [l, r) 左闭右开

template <typename T>
struct RangeAdder {
  int n; Fenwick<T> t1, t2;
  RangeAdder(int n) : n(n), t1(n + 1), t2(n + 1) {}
  void add(int l, int r, T v) {
    t1.add(l, v); t1.add(r, -v);
    t2.add(l, v * l); t2.add(r, -v * r);
  }
  T preSum(int i) { return t1.sum(i) * i - t2.sum(i); }
  T query(int l, int r) { return preSum(r) - preSum(l); }
};
