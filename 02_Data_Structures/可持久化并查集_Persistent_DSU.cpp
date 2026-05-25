// ============================================================
// Category: 数据结构 (Data Structures)
// Template: 可持久化并查集 (Persistent DSU)
// Description: 可持久化并查集 (Persistent DSU)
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


struct PersistentDSU {
  struct Node { int lc = 0, rc = 0, val = 0; };
  vector<Node> nodes;
  vector<int> roots, comp;
  int n;
  PersistentDSU(int n_, int q) : n(n_) {
    nodes.reserve((n + q) * (__lg(n) + 3));
    roots = {build(0, n - 1, 0)}; // fa: 0=identity, later versions store actual parent
    roots.push_back(build(0, n - 1, 1)); // sz: initial size=1
    comp.push_back(n);
  }
  int build(int l, int r, int type) {
    int p = nodes.size(); nodes.emplace_back();
    if (l == r) { nodes[p].val = (type == 0 ? l : 1); return p; }
    int m = (l + r) >> 1;
    nodes[p].lc = build(l, m, type);
    nodes[p].rc = build(m + 1, r, type);
    return p;
  }
  int upd(int pre, int l, int r, int pos, int val) {
    int p = nodes.size(); nodes.push_back(nodes[pre]);
    if (l == r) { nodes[p].val = val; return p; }
    int m = (l + r) >> 1;
    if (pos <= m) nodes[p].lc = upd(nodes[pre].lc, l, m, pos, val);
    else nodes[p].rc = upd(nodes[pre].rc, m + 1, r, pos, val);
    return p;
  }
  int qry(int p, int l, int r, int pos) {
    if (l == r) return nodes[p].val;
    int m = (l + r) >> 1;
    if (pos <= m) return qry(nodes[p].lc, l, m, pos);
    return qry(nodes[p].rc, m + 1, r, pos);
  }
  int find(int ver, int x) {
    int p = qry(roots[ver * 2], 0, n - 1, x);
    if (p == x) return x;
    int rt = find(ver, p);
    roots[ver * 2] = upd(roots[ver * 2], 0, n - 1, x, rt);
    return rt;
  }
  int merge(int ver, int u, int v) {
    int newVer = roots.size() / 2;
    roots.push_back(roots[ver * 2]);
    roots.push_back(roots[ver * 2 + 1]);
    comp.push_back(comp[ver]);
    u = find(newVer, u); v = find(newVer, v);
    if (u == v) return newVer;
    int su = qry(roots[newVer * 2 + 1], 0, n - 1, u);
    int sv = qry(roots[newVer * 2 + 1], 0, n - 1, v);
    if (su < sv) swap(u, v);
    roots[newVer * 2] = upd(roots[newVer * 2], 0, n - 1, v, u);
    roots[newVer * 2 + 1] = upd(roots[newVer * 2 + 1], 0, n - 1, u, su + sv);
    comp[newVer]--;
    return newVer;
  }
  bool same(int ver, int u, int v) { return find(ver, u) == find(ver, v); }
  int size(int ver, int x) { return qry(roots[ver * 2 + 1], 0, n - 1, find(ver, x)); }
  int count(int ver) { return comp[ver]; }
};
