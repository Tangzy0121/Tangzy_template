// ============================================================
// Category: 图论 (Graph Theory)
// Template: 虚树 (Virtual Tree)
// Description: 给定 k 个关键点, 按 dfs 序排序后建出只含关键点+LCA的压缩树 O(k log k)。总点数\le 2k。 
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


// 前提: 已有 LCA 类和 in[], out[] 时间戳
vector<vector<int>> build_virtual_tree(const vector<int> &key, const LCA &lca) {
  vector<int> nodes = key;
  sort(nodes.begin(), nodes.end(), [&](int a, int b) { return lca.in[a] < lca.in[b]; });
  for (int i = 0; i + 1 < (int)key.size(); i++)
  nodes.push_back(lca.lca(key[i], key[i + 1]));
  sort(nodes.begin(), nodes.end(), [&](int a, int b) { return lca.in[a] < lca.in[b]; });
  nodes.erase(unique(nodes.begin(), nodes.end()), nodes.end());
  vector<vector<int>> vt(nodes.size() + 1); // 需映射回原编号
  vector<int> stk;
  for (int u : nodes) {
    while (!stk.empty() && !(lca.in[stk.back()] <= lca.in[u] && lca.in[u] <= lca.out[stk.back()]))
    stk.pop_back();
    if (!stk.empty()) {
      vt[stk.back()].push_back(u);
      vt[u].push_back(stk.back());
    }
    stk.push_back(u);
  }
  return vt;
}
