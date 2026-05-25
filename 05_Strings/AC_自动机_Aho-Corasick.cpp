// ============================================================
// Category: 字符串 (Strings)
// Template: AC 自动机 (Aho-Corasick)
// Description: AC 自动机 (Aho-Corasick)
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


struct AC {
  static const int SIGMA = 26;
  struct Node {
    int next[SIGMA], fail, cnt;
    Node() { memset(next, 0, sizeof next);
    fail = cnt = 0;
    };
  };
  vector<Node> nodes; vector<int> endpos;
  AC() { nodes.emplace_back(); }
  int ord(char c) { return c - 'a'; }
  int insert(const string &s) {
    int p = 0;
    for (char c : s) { int b = ord(c);
      if (!nodes[p].next[b]) {
        nodes[p].next[b] = nodes.size();
        nodes.emplace_back();
      }
      p = nodes[p].next[b];
    }
    nodes[p].cnt++; endpos.push_back(p);
    return p;
  }
  void build() {
    queue<int> q;
    for (int i = 0; i < SIGMA; i++) if (nodes[0].next[i]) q.push(nodes[0].next[i]);
    while (!q.empty()) {
      int u = q.front(); q.pop();
      for (int i = 0; i < SIGMA; i++) {
        int &v = nodes[u].next[i];
        if (v) {
          nodes[v].fail = nodes[nodes[u].fail].next[i];
          q.push(v);
        }
        else v = nodes[nodes[u].fail].next[i];
      }
    }
  }
  int query(const string &t) {
    int p = 0, res = 0;
    for (char c : t) { p = nodes[p].next[ord(c)];
      for (int v = p; v && nodes[v].cnt != -1; v = nodes[v].fail) {
        res += nodes[v].cnt; nodes[v].cnt = -1;
      }
    }
    return res;
  }
  vector<int> count(const string &t) {
    int n = endpos.size(); vector<int> res(n);
    vector<int> deg(nodes.size()), sum(nodes.size());
    for (int i = 0; i < (int)nodes.size(); i++) deg[nodes[i].fail]++;
    int p = 0;
    for (char c : t) {
      p = nodes[p].next[ord(c)];
      sum[p]++;
    }
    queue<int> q;
    for (int i = 0; i < (int)nodes.size(); i++) if (!deg[i]) q.push(i);
    while (!q.empty()) {
      int u = q.front();
      q.pop();
      int f = nodes[u].fail; sum[f] += sum[u];
      if (--deg[f] == 0) q.push(f);
    }
    for (int i = 0; i < n; i++) res[i] = sum[endpos[i]];
    return res;
  }
};
