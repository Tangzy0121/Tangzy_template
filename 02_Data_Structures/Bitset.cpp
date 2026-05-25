// ============================================================
// Category: 数据结构 (Data Structures)
// Template: Bitset
// Description: 手写压位 bitset, 支持 << >> \& | \^{} count, 性能接近 std::bitset 但支持动态长度。 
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


struct Bitset {
  using u64 = uint64_t;
  int n; vector<u64> bits;
  Bitset(int n_) : n(n_), bits((n_ + 63) / 64) {}
  void set(int pos) { bits[pos >> 6] |= 1ULL << (pos & 63); }
  void reset(int pos) { bits[pos >> 6] &= ~(1ULL << (pos & 63)); }
  bool test(int pos) const { return bits[pos >> 6] >> (pos & 63) & 1; }
  int count() const {
    int res = 0;
    for (auto x : bits) res += __builtin_popcountll(x);
    return res;
  }
  Bitset& operator<<=(int shift) {
    int s = shift >> 6, r = shift & 63;
    for (int i = (int)bits.size() - 1; i >= 0; i--) {
      u64 v = bits[i];
      bits[i] = 0;
      if (i >= s) bits[i] |= v << r;
      if (r && i > s) bits[i] |= bits[i - s - 1] >> (64 - r);
    }
    return *this;
  }
  Bitset& operator&=(const Bitset &rhs) {
    for (int i = 0; i < (int)bits.size(); i++) bits[i] &= rhs.bits[i];
    return *this;
  }
  Bitset operator&(const Bitset &rhs) const { return Bitset(*this) &= rhs; }
  // 类似实现 | ^
};
