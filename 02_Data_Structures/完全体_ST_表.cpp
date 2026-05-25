// 完全体 ST 表
// 区间约定: [l, r) 左闭右开
// Category: 数据结构 (Data Structures)

template<typename T, auto Pred = [](T a, T b) { return max(a, b); }, bool Insert = false>
struct SparseTable {
  vector<vector<T>> st;
  int n, logn;
  int last = 0;
  SparseTable(int n) : SparseTable(vector<T>(n + 1)) {}
  SparseTable(const vector<T> &a) : n(a.size()), logn(__lg(n)) {
    st.resize(logn + 1, vector<T>(n));
    st[0] = a;
    for (int k = 1; k <= logn; k ++) {
      for (int i = (1 << k) - 1; i < n; i ++) {
        st[k][i] = Pred(st[k - 1][i], st[k - 1][i - (1 << (k - 1))]);
      }
    }
  }
  T query(int l, int r) {
    if constexpr (Insert) {
      while (last < r) update_index(last ++);
    }
    int k = __lg(r - l);
    return Pred(st[k][l], st[k][r - (1 << k)]);
  }
  void update(int l, int r, const T &x) {
    int k = __lg(r - l);
    st[k][l] = Pred(st[k][l], x);
    st[k][r - (1 << k)] = Pred(st[k][r - (1 << k)], x);
  }
  vector<T>& make() {
    for (int k = logn; k > 0; k --) {
      for (int i = (1 << k) - 1; i < n; i ++) {
        st[k - 1][i] = Pred(st[k - 1][i], st[k][i]);
        st[k - 1][i - (1 << (k - 1))] = Pred(st[k - 1][i - (1 << (k - 1))], st[k][i]);
      }
    }
    return st[0];
  }
  template<bool E = Insert, typename = enable_if_t<E>>
  void update_index(int i) {
    for (int k = 1; k <= logn; k ++) {
      if (i - (1 << k) + 1 < 0) break;
      st[k][i] = Pred(st[k - 1][i], st[k - 1][i - (1 << (k - 1))]);
    }
  }
  template<bool E = Insert, typename = enable_if_t<E>>
  void insert(int index, const T &x) {
    assert(index >= last);
    st[0][index] = x;
  }
};
