// ============================================================
// Category: 数据结构 (Data Structures)
// Template: 树状数组 (Fenwick Tree / BIT) - 基础树状数组 (1D)
// Description: 树状数组 (Fenwick Tree / BIT) - 基础树状数组 (1D)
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


template <typename T>
struct Fenwick {
  int n; vector<T> a;
  Fenwick(int n_ = 0) { init(n_); }
  Fenwick(const vector<T> &v) {
    n = v.size(); a.assign(n, T{});
    for (int i = 1; i <= n; i++) {
      a[i - 1] = a[i - 1] + v[i - 1];
      int j = i + (i & -i);
      if (j <= n) a[j - 1] = a[j - 1] + a[i - 1];
    }
  }
  void init(int n_) {
    n = n_;
    a.assign(n, T{});
  }
  void add(int x, const T &v) {
    for (int i = x + 1; i <= n; i += i & -i) a[i - 1] = a[i - 1] + v;
  }
  T sum(int x) {
    T ans{};
    for (int i = x; i > 0; i -= i & -i) ans = ans + a[i - 1];
    return ans;
  }
  T rangeSum(int l, int r) { return sum(r) - sum(l); }
  int select(const T &k) {
    int x = 0; T cur{};
    for (int i = 1 << std::__lg(n); i; i /= 2) {
      if (x + i <= n && cur + a[x + i - 1] < k) {
        x += i;
        cur = cur + a[x - 1];
      }
    }
    return x;
  }
};
