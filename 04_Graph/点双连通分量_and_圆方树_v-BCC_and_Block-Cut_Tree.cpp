// ============================================================
// Category: 图论 (Graph Theory)
// Template: 点双连通分量 \& 圆方树 (v-BCC \& Block-Cut Tree)
// Description: 点双连通分量 \& 圆方树 (v-BCC \& Block-Cut Tree)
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


struct BlockCutTree {
  int n;
  vector<vector<int>> g;
  vector<int> dfn, low, stk;
  int cnt, cur;
  BlockCutTree(const vector<vector<int>> &g_)
      : n(g_.size()), g(g_), dfn(n, -1), low(n), cnt(0), cur(0) {}
  void dfs(int x) {
    stk.push_back(x);
    dfn[x] = low[x] = cur++;
    for (int y : g[x]) {
      if (dfn[y] == -1) {
        dfs(y);
        low[x] = min(low[x], low[y]);
        if (low[y] == dfn[x]) {
          int v;
          do {
            v = stk.back(); stk.pop_back();
            edges.emplace_back(n + cnt, v);
          } while (v != y);
          edges.emplace_back(x, n + cnt);
          cnt++;
        }
      } else {
        low[x] = min(low[x], dfn[y]);
      }
    }
  }
  pair<int, vector<pair<int, int>>> work() {
    edges.clear();
    for (int i = 0; i < n; i++)
      if (dfn[i] == -1) { stk.clear(); dfs(i); }
    return {cnt, edges};
  }
private:
  vector<pair<int, int>> edges;
};

// 独立 v-BCC 分解 (返回每个点所属的 BCC 编号)
struct BCC {
  int n, cnt = 0, cur = 0;
  vector<vector<int>> g;
  vector<int> dfn, low, stk, bcc_id;
  BCC(const vector<vector<int>> &g_) : n(g_.size()), g(g_),
    dfn(n, -1), low(n), bcc_id(n, -1) {}
  void dfs(int x, int p) {
    dfn[x] = low[x] = cur++;
    stk.push_back(x);
    int child = 0;
    for (int y : g[x]) {
      if (y == p) continue;
      if (dfn[y] == -1) {
        child++; dfs(y, x);
        low[x] = min(low[x], low[y]);
        if (low[y] >= dfn[x]) {
          while (true) {
            int v = stk.back(); stk.pop_back();
            bcc_id[v] = cnt;
            if (v == y) break;
          }
          bcc_id[x] = cnt;  // x 属于此 BCC 但不弹出
          cnt++;
        }
      } else {
        low[x] = min(low[x], dfn[y]);
      }
    }
    if (p == -1 && child == 0) { bcc_id[x] = cnt++; } // 孤立点
  }
  vector<int> work() {
    for (int i = 0; i < n; i++)
      if (dfn[i] == -1) { stk.clear(); dfs(i, -1); }
    return bcc_id;
  }
};
