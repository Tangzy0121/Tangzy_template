// ============================================================
// Category: 数据结构 (Data Structures)
// Template: 完全体 ST 表
// Description: 完全体 ST 表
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


template<typename T, auto Pred = [](T a, T b) { return max(a, b); }, bool Insert = false>
struct SparseTable {
  vector<vector<T>> st;
  int n, logn;
  int last = 0;
  sparse_table(int n) : sparse_table(vector<T>(n + 1)) {}
  sparse_table(const vector<T> &a) : n(a.size()), logn(__lg(n)) {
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
      while (last <= r) update_index(last ++);
    }
    int k = __lg(r - l + 1);
    return Pred(st[k][r], st[k][l + (1 << k) - 1]);
  }
  void update(int l, int r, const T &x) {
    int k = __lg(r - l + 1);
    st[k][r] = Pred(st[k][r], x);
    st[k][l + (1 << k) - 1] = Pred(st[k][l + (1 << k) - 1], x);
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
