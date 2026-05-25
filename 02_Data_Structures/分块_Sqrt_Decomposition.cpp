// ============================================================
// Category: 数据结构 (Data Structures)
// Template: 分块 (Sqrt Decomposition)
// Description: 分块 (Sqrt Decomposition)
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


template<typename Tag, typename Info>
struct SqrtBlocks {
  int n, B; vector<i64> a;
  vector<Tag> tag; vector<Info> info;
  SqrtBlocks(const vector<int> &v) : n(v.size()), B(sqrt(n) + 1) {
    a = vector<i64>(v.begin(), v.end());
    tag.resize(n / B + 2); info.resize(n / B + 2);
    for (int i = 0; i < n; i++) info[i / B] = info[i / B] + Info(a[i]);
  }
  int block(int i) { return i / B; }
  void update(int l, int r, Tag t) {
    int L = block(l), R = block(r);
    if (L == R) {
      for (int i = l; i <= r; i++) {
        a[i] += t.v;
        info[L].apply_single(t);
      }
      return;
    }
    for (int i = l; i < (L + 1) * B; i++) {
      a[i] += t.v;
      info[L].apply_single(t);
    }
    for (int i = L + 1; i < R; i++) {
      tag[i] = tag[i] + t;
      info[i].apply_block(t, B);
    }
    for (int i = R * B; i <= r; i++) {
      a[i] += t.v;
      info[R].apply_single(t);
    }
  }
  Info query(int l, int r) {
    int L = block(l), R = block(r); Info res;
    if (L == R) {
      for (int i = l;
      i <= r;
      i++) res = res + Info(a[i] + tag[L].v);
      return res;
    }
    for (int i = l; i < (L + 1) * B; i++) res = res + Info(a[i] + tag[L].v);
    for (int i = L + 1; i < R; i++) res = res + info[i];
    for (int i = R * B; i <= r; i++) res = res + Info(a[i] + tag[R].v);
    return res;
  }
};
