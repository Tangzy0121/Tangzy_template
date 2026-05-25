// ST 表 (Sparse Table)
// 区间约定: [from, to) 左闭右开
// Category: 数据结构 (Data Structures)

template <typename T, class F>
struct SparseTable {
  int n;
  vector<vector<T>> mat;
  F func;
  SparseTable(const vector<T> &a, F f) : func(f) {
    n = static_cast<int>(a.size());
    int max_log = bit_width(uint64_t(n));
    mat.resize(max_log);
    mat[0] = a;
    for (int j = 1; j < max_log; j++) {
      mat[j].resize(n - (1 << j) + 1);
      for (int i = 0; i <= n - (1 << j); i++) {
        mat[j][i] = func(mat[j - 1][i], mat[j - 1][i + (1 << (j - 1))]);
      }
    }
  }
  T query(int from, int to) const {
    int lg = bit_width(uint64_t(to - from)) - 1;
    return func(mat[lg][from], mat[lg][to - (1 << lg)]);
  }
};
