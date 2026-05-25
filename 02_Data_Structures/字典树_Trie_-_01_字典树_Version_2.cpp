// ============================================================
// Category: 数据结构 (Data Structures)
// Template: 字典树 (Trie) - 01 字典树 (Version 2)
// Description: 字典树 (Trie) - 01 字典树 (Version 2)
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


// 01 字典树(高位到低位)
template<typename T = int, int L = 31>
struct BitTrie {
  vector<array<int, 2>> ch;
  vector<int> cnt;
  int sz = 1;
  bit_trie(int n) : ch(n * L + 2), cnt(n * L + 2) {}
  void update(T x, int v) {
    int p = 1;
    for (int i = L - 1; i >= 0; i --) {
      int b = x >> i & 1;
      if (!ch[p][b]) ch[p][b] = ++ sz;
      p = ch[p][b];
      cnt[p] += v;
    }
  }
  void insert(T x) { update(x, 1); }
  void erase(T x) { update(x, -1); }
  T get_max(T x) {
    int p = 1;
    T res = 0;
    for (int i = L - 1; i >= 0; i --) {
      int b = x >> i & 1;
      if (cnt[ch[p][b ^ 1]]) {
        res |= 1 << i;
        p = ch[p][b ^ 1];
      }
      else if (cnt[ch[p][b]]){
        p = ch[p][b];
      }
      else {
        return 0;
      }
    }
    return res;
  }
  T get_min(T x) {
    int p = 1;
    T res = 0;
    for (int i = L - 1; i >= 0; i --) {
      int b = x >> i & 1;
      if (cnt[ch[p][b]]) {
        p = ch[p][b];
      }
      else if (cnt[ch[p][b ^ 1]]) {
        res |= 1 << i;
        p = ch[p][b ^ 1];
      }
      else {
        return numeric_limits<T>::max();
      }
    }
    return res;
  }
  int less_than(T x, T limit) {
    int p = 1;
    int res = 0;
    for (int i = L - 1; i >= 0; i --) {
      int b = x >> i & 1;
      int lb = limit >> i & 1;
      if (lb == 1) {
        res += cnt[ch[p][b]];
        p = ch[p][b ^ 1];
      }
      else {
        p = ch[p][b];
      }
      if (!p) return res;
    }
    res += cnt[p];
    return res;
  }
  void clear() {
    for (int i = 1; i <= sz; i ++) {
      ch[i] = {0, 0};
      cnt[i] = 0;
    }
    sz = 1;
  }
};
