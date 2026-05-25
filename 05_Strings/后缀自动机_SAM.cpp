// ============================================================
// Category: 字符串 (Strings)
// Template: 后缀自动机 (SAM)
// Description: 后缀自动机 (SAM)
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


struct SAM {
  struct Node {
    int len, link, next[26];
    Node() { memset(next, 0, sizeof next);
    };
  };
  vector<Node> nodes; int last;
  SAM() {
    nodes.emplace_back();
    nodes[0].len = 0;
    nodes[0].link = -1;
    last = 0;
  }
  void extend(int c) {
    int cur = nodes.size(); nodes.emplace_back(); nodes[cur].len = nodes[last].len + 1;
    int p = last;
    while (p != -1 && !nodes[p].next[c]) {
      nodes[p].next[c] = cur;
      p = nodes[p].link;
    }
    if (p == -1) nodes[cur].link = 0;
    else {
      int q = nodes[p].next[c];
      if (nodes[p].len + 1 == nodes[q].len) nodes[cur].link = q;
      else {
        int clone = nodes.size(); nodes.push_back(nodes[q]);
        nodes[clone].len = nodes[p].len + 1;
        while (p != -1 && nodes[p].next[c] == q) {
          nodes[p].next[c] = clone;
          p = nodes[p].link;
        }
        nodes[q].link = nodes[cur].link = clone;
      }
    }
    last = cur;
  }
  long long distinct() {
    long long res = 0;
    for (int i = 1; i < (int)nodes.size(); i++) res += nodes[i].len - nodes[nodes[i].link].len;
    return res;
  }
  vector<int> calc_endpos() {
    vector<int> cnt(nodes.size()), order(nodes.size());
    for (int i = 0; i < (int)order.size(); i++) order[i] = i;
    sort(order.begin(), order.end(), [&](int a, int b) { return nodes[a].len > nodes[b].len; });
    for (int p = last; p; p = nodes[p].link) cnt[p] = 1;
    for (int u : order) {
      int lk = nodes[u].link;
      if (lk != -1) cnt[lk] += cnt[u];
    }
    cnt[0] = 0;
    return cnt;
  }
};
