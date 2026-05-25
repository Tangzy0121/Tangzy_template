// ============================================================
// Category: 数据结构 (Data Structures)
// Template: 字典树 (Trie) - 普通字典树 (Version 2)
// Description: 字典树 (Trie) - 普通字典树 (Version 2)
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


auto lower_mapping = [](char c) { return c - 'a'; }; // 小写字母
auto upper_mapping = [](char c) { return c - 'A'; }; // 大写字母
auto insensitive_mapping = [](char c) { return tolower(c) - 'a'; }; // 大小写不敏感
auto alpha_mapping = [](char c) { // 小写 + 大写
  if (isupper(c)) return c - 'A' + 26;
  return c - 'a';
};
auto alnum_mapping = [](char c) { // 小写 + 大写 + 数字
  if (islower(c)) return c - 'a';
  if (isupper(c)) return c - 'A' + 26;
  return c - '0' + 52;
};
auto no_mapping = [](int c) { return c; }; // 不做映射，用于值域较小的 vector

template<typename Node, int C=26, auto mapping = lower_mapping,
bool WithLazy = false, typename Tag = i64>
struct Trie {
  vector<Node> nodes;
  conditional_t<WithLazy, vector<Tag>, nullptr_t> tags;
  vector<array<int, C>> ch;
  int root = 1, sz = 1;
  Trie(int maxn) : nodes(maxn + 2), ch(maxn + 2) {
    if constexpr (WithLazy) tags.resize(maxn + 2);
  }
  void apply(int p, Tag lz) {
    nodes[p].apply(lz);
    if constexpr (WithLazy) tags[p] += lz;
  }
  void push_down(int p) {
    for (int i = 0; i < C; i ++) {
      int next = ch[p][i];
      if (!next) continue;
      apply(next, tags[p]);
    }
    tags[p] = Tag();
  }
  template<typename Container, typename Callback>
  void insert(const Container &s, const Callback &callback) {
    auto dfs = [&](auto &self, int &p, size_t i) {
      if (!p) p = ++ sz;
      if (i == s.size()) {
        callback(nodes[p]);
        return;
      }
      if constexpr (WithLazy) push_down(p);
      int &next = ch[p][mapping(s[i])];
      nodes[p] -= nodes[next];
      self(self, next, i + 1);
      nodes[p] += nodes[next];
    };
    dfs(dfs, root, 0);
  };
  template<typename Container>
  void update(const Container &s, const Tag& tag) {
    auto dfs = [&](auto &self, int &p, size_t i) {
      if (!p) return;
      if (i == s.size()) {
        apply(p, tag);
        return;
      }
      if constexpr (WithLazy) push_down(p);
      int &next = ch[p][mapping(s[i])];
      nodes[p] -= nodes[next];
      self(self, next, i + 1);
      nodes[p] += nodes[next];
    };
    dfs(dfs, root, 0);
  }
  template<typename Container, typename Callback>
  void query(const Container &s, const Callback &callback) {
    auto dfs = [&](auto &self, int &p, size_t i) {
      if (!p) return;
      if (i == s.size()) {
        callback(nodes[p], true);
        return;
      }
      callback(nodes[p], false);
      if constexpr (WithLazy) push_down(p);
      self(self, ch[p][mapping(s[i])], i + 1);
    };
    dfs(dfs, root, 0);
  }
  int size() { return sz; }
  array<int, C>& operator[](int p) { return ch[p]; }
  void clear() {
    for (int i = 1; i <= sz; i ++) {
      nodes[i] = Node();
      ch[i].fill(0);
      if constexpr (WithLazy) tags[i] = Tag();
    }
    sz = 1;
  }
};
struct Node {
  int cnt = 0;
  void operator+=(const Node &rhs) {}
  void operator-=(const Node &rhs) {}
};
