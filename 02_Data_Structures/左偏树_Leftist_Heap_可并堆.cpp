// ============================================================
// Category: 数据结构 (Data Structures)
// Template: 左偏树 (Leftist Heap / 可并堆)
// Description: 左偏树 (Leftist Heap / 可并堆)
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


template<typename T>
struct LeftistHeap {
  vector<T> val; vector<int> ls, rs, dist;
  LeftistHeap(int maxn) : val(maxn + 1), ls(maxn + 1), rs(maxn + 1), dist(maxn + 1) {}
  int push(const T &x) {
    int p = 1; while (val[p] != T()) p++; // 从 free list 取节点 (简化: 顺序分配)
    val[p] = x; ls[p] = rs[p] = 0; dist[p] = 1;
    return p;
  }
  int merge(int u, int v) {
    if (!u || !v) return u | v;
    if (val[u] > val[v]) swap(u, v); // 小根堆
    rs[u] = merge(rs[u], v);
    if (dist[ls[u]] < dist[rs[u]]) swap(ls[u], rs[u]);
    dist[u] = dist[rs[u]] + 1;
    return u;
  }
  T top(int p) { return val[p]; }
  int pop(int &p) { return p = merge(ls[p], rs[p]); }
};
