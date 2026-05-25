// 树状数组 (Fenwick Tree / BIT) - 二维区间修改区间查询 (2D Range BIT)
// Category: 数据结构 (Data Structures)
// 区间约定: [l, r) 左闭右开, 0-indexed

template <typename T>
struct FenwickRange2D {
  Fenwick2D<T> t1, t2, t3, t4;
  FenwickRange2D(int n, int m) : t1(n, m), t2(n, m), t3(n, m), t4(n, m) {}
  void add(int x, int y, T v) {
    t1.add(x, y, v); t2.add(x, y, v * x);
    t3.add(x, y, v * y); t4.add(x, y, v * x * y);
  }
  void add(int x1, int y1, int x2, int y2, T v) {
    add(x1, y1, v); add(x2, y1, -v);
    add(x1, y2, -v); add(x2, y2, v);
  }
  T preSum(int x, int y) {
    return t1.sum(x, y) * x * y - t2.sum(x, y) * y
         - t3.sum(x, y) * x + t4.sum(x, y);
  }
  T query(int x1, int y1, int x2, int y2) {
    return preSum(x2, y2) - preSum(x1, y2) - preSum(x2, y1) + preSum(x1, y1);
  }
};
