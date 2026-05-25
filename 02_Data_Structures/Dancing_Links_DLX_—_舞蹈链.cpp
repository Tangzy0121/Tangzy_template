// ============================================================
// Category: 数据结构 (Data Structures)
// Template: Dancing Links (DLX — 舞蹈链)
// Description: Dancing Links (DLX — 舞蹈链)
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


struct DLX {
  static constexpr int MAXN = 10000;

  int L[MAXN], R[MAXN], U[MAXN], D[MAXN];
  int col[MAXN], row[MAXN];
  int sz[MAXN], ans[MAXN], ansSz;
  int tot;

  void init(int m) {
    for (int i = 0; i <= m; i++) {
      L[i] = i - 1; R[i] = i + 1;
      U[i] = D[i] = i;
      sz[i] = 0;
    }
    L[0] = m; R[m] = 0;
    tot = m; ansSz = 0;
  }

  void addRow(int r, const vector<int>& cols) {
    int first = tot + 1;
    for (int c : cols) {
      tot++; row[tot] = r; col[tot] = c; sz[c]++;
      U[tot] = U[c]; D[tot] = c;
      D[U[c]] = tot; U[c] = tot;
      if (tot == first) { L[tot] = R[tot] = tot; }
      else {
        L[tot] = tot - 1; R[tot] = first;
        R[tot - 1] = tot; L[first] = tot;
      }
    }
  }

  void remove(int c) {
    L[R[c]] = L[c]; R[L[c]] = R[c];
    for (int i = D[c]; i != c; i = D[i]) {
      for (int j = R[i]; j != i; j = R[j]) {
        U[D[j]] = U[j]; D[U[j]] = D[j];
        sz[col[j]]--;
      }
    }
  }

  void restore(int c) {
    for (int i = U[c]; i != c; i = U[i]) {
      for (int j = L[i]; j != i; j = L[j]) {
        U[D[j]] = j; D[U[j]] = j;
        sz[col[j]]++;
      }
    }
    L[R[c]] = c; R[L[c]] = c;
  }

  bool dance() {
    if (R[0] == 0) return true;
    int c = R[0];
    for (int i = R[0]; i != 0; i = R[i]) {
      if (sz[i] < sz[c]) c = i;
    }
    remove(c);
    for (int i = D[c]; i != c; i = D[i]) {
      ans[ansSz++] = row[i];
      for (int j = R[i]; j != i; j = R[j]) remove(col[j]);
      if (dance()) return true;
      for (int j = L[i]; j != i; j = L[j]) restore(col[j]);
      ansSz--;
    }
    restore(c);
    return false;
  }
};
