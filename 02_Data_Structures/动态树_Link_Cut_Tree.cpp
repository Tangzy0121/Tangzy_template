// ============================================================
// Category: 数据结构 (Data Structures)
// Template: 动态树 (Link Cut Tree)
// Description: 动态树 (Link Cut Tree)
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


template<bool rooted>
struct LinkCutTree {
  struct Node {
    int id; Node *ch[2], *p; bool rev;
    // Info / Tag (示例: 路径和/路径加法)
    int val, sum, tag;
    Node(int id_) : id(id_), ch{nullptr, nullptr}, p(nullptr), rev(false), val(0), sum(0), tag(0) {}
    void push() {
      if (rev) {
        swap(ch[0], ch[1]);
        if (ch[0]) ch[0]->rev ^= 1;
        if (ch[1]) ch[1]->rev ^= 1;
        rev = false;
      }
      if (tag) {
        if (ch[0]) {
          ch[0]->val += tag;
          ch[0]->sum += tag * ch[0]->sz();
          ch[0]->tag += tag;
        }
        if (ch[1]) {
          ch[1]->val += tag;
          ch[1]->sum += tag * ch[1]->sz();
          ch[1]->tag += tag;
        }
        tag = 0;
      }
    }
    void pull() {
      sum = val;
      if (ch[0]) {
        ch[0]->p = this;
        sum += ch[0]->sum;
      }
      if (ch[1]) {
        ch[1]->p = this;
        sum += ch[1]->sum;
      }
    }
    int sz() { return 1 + (ch[0] ? ch[0]->sz() : 0) + (ch[1] ? ch[1]->sz() : 0); }
    bool isRoot() { return !p || (p->ch[0] != this && p->ch[1] != this); }
    bool dir()  { return p->ch[1] == this; }
  };
  vector<Node*> nodes;
  LinkCutTree(int n) {
    nodes.resize(n);
    for (int i = 0;
    i < n;
    i++) nodes[i] = new Node(i);
  }
  void rotate(Node *x) {
    Node *y = x->p, *z = y->p; int k = x->dir();
    if (!y->isRoot()) z->ch[y->dir()] = x;
    x->p = z; y->ch[k] = x->ch[!k];
    if (x->ch[!k]) x->ch[!k]->p = y;
    x->ch[!k] = y; y->p = x; y->pull(); x->pull();
  }
  void splay(Node *x) {
    static vector<Node*> stk; stk.clear();
    for (Node *u = x; ; u = u->p) {
      stk.push_back(u);
      if (u->isRoot()) break;
    }
    while (!stk.empty()) {
      stk.back()->push();
      stk.pop_back();
    }
    while (!x->isRoot()) {
      if (!x->p->isRoot()) rotate(x->dir() == x->p->dir() ? x->p : x);
      rotate(x);
    }
  }
  Node* access(Node *x) {
    Node *last = nullptr;
    for (Node *u = x; u; u = u->p) {
      splay(u);
      u->ch[1] = last;
      u->pull();
      last = u;
    }
    splay(x); return last;
  }
  void makeRoot(int i) {
    access(nodes[i]);
    nodes[i]->rev ^= 1;
  }
  int  findRoot(int i) { Node *x = access(nodes[i]);
  while (x->push(), x->ch[0]) x = x->ch[0]; splay(x); return x->id; }
  bool connected(int i, int j) { return findRoot(i) == findRoot(j); }
  bool link(int i, int j) {
    if (connected(i, j)) return false;
    if (!rooted) makeRoot(i);
    access(nodes[i]); access(nodes[j]);
    nodes[i]->p = nodes[j]; return true;
  }
  bool cut(int i, int j) {
    if (i == j || !connected(i, j)) return false;
    makeRoot(i); access(nodes[j]); splay(nodes[i]);
    if (nodes[i]->ch[1] != nodes[j] || nodes[j]->ch[0]) return false;
    nodes[i]->ch[1] = nullptr; nodes[j]->p = nullptr;
    nodes[i]->pull(); return true;
  }
  int lca(int i, int j) {
    access(nodes[i]);
    return access(nodes[j])->id;
  }
  void applyPath(int i, int j, int val) {
    makeRoot(i);
    access(nodes[j]);
    nodes[j]->tag += val;
  }
  int queryPath(int i, int j)  {
    makeRoot(i);
    access(nodes[j]);
    return nodes[j]->sum;
  }
};
