// 树状数组 (Fenwick Tree / BIT) - 二维树状数组 (2D BIT)
// Category: 数据结构 (Data Structures)
// 区间约定: [l, r) 左闭右开, 0-indexed

template <typename T>
struct Fenwick2D {
  int n, m; vector<vector<T>> data;
  Fenwick2D(int n, int m) : n(n), m(m), data(n, vector<T>(m)) {}
  void add(int x, int y, T v) {
    for (int i = x; i < n; i |= i + 1)
    for (int j = y; j < m; j |= j + 1) data[i][j] += v;
  }
  T sum(int x, int y) {
    T res{};
    for (int i = x; i >= 0; i = (i & (i + 1)) - 1)
    for (int j = y; j >= 0; j = (j & (j + 1)) - 1) res += data[i][j];
    return res;
  }
  T query(int x1, int y1, int x2, int y2) {
    return sum(x2 - 1, y2 - 1) - sum(x1 - 1, y2 - 1) - sum(x2 - 1, y1 - 1) + sum(x1 - 1, y1 - 1);
  }
};
