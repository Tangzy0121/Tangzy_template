// ============================================================
// Category: 字符串 (Strings)
// Template: 回文自动机 (PAM / Palindrome Automaton)
// Description: 回文自动机 (PAM / Palindrome Automaton)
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


struct PAM {
  struct Node {
    int len, fail, cnt, next[26];
    Node() { memset(next, 0, sizeof next);
    };
  };
  vector<Node> nodes; string s; int last;
  PAM(const string &_s) : s(_s), last(0) {
    nodes.emplace_back(); nodes[0].len = 0; nodes[0].fail = 1;  // 偶根
    nodes.emplace_back(); nodes[1].len = -1; nodes[1].fail = 1; // 奇根
    for (int i = 0; i < (int)s.size(); i++) extend(i);
  }
  int get_fail(int p, int pos) {
    while (pos - nodes[p].len - 1 < 0 || s[pos] != s[pos - nodes[p].len - 1])
    p = nodes[p].fail;
    return p;
  }
  void extend(int pos) {
    int c = s[pos] - 'a';
    int p = get_fail(last, pos);
    if (!nodes[p].next[c]) {
      int now = nodes.size(); nodes.emplace_back();
      nodes[now].len = nodes[p].len + 2;
      nodes[now].fail = nodes[get_fail(nodes[p].fail, pos)].next[c];
      nodes[p].next[c] = now;
    }
    last = nodes[p].next[c];
    nodes[last].cnt++;
  }
  // 基于 fail 树拓扑序统计出现次数 (倒序)
  void calc_cnt() {
    for (int i = nodes.size() - 1; i >= 0; i--)
    nodes[nodes[i].fail].cnt += nodes[i].cnt;
  }
  i64 total_count() { calc_cnt(); i64 res = 0;
  for (int i = 2; i < (int)nodes.size(); i++) res += nodes[i].cnt; return res; }
};
