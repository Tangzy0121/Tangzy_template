// ============================================================
// Category: 数学 (Mathematics)
// Template: 线性基 (XOR Basis)
// Description: 线性基 (XOR Basis)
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


template<typename T>
struct Basis {
  int sz; array<T, 64> base;
  Basis() {
    sz = 0;
    fill(base.begin(), base.end(), 0);
  }
  void insert(T x) {
    for (int i = 63; i >= 0; i--) {
      if (!(x >> i & 1)) continue;
      if (!base[i]) {
        base[i] = x;
        sz++;
        return;
      }
      x ^= base[i];
    }
  }
  T maxXor() { T res = 0;
    for (int i = 63; i >= 0; i--) if ((res ^ base[i]) > res) res ^= base[i];
    return res;
  }
  T minXor() { if (sz == 0) return -1;
    for (int i = 0; i <= 63; i++) if (base[i]) return base[i]; return -1;
  }
  T kth(T k) { // 第 k 小, k 从 1 开始
    array<T, 64> b; int m = 0;
    for (int i = 0; i <= 63; i++) if (base[i]) b[m++] = base[i];
    for (int i = m - 1; i >= 0; i--)
    for (int j = i - 1; j >= 0; j--)
    if ((b[i] ^ b[j]) < b[i]) b[i] ^= b[j];
    if (sz < 64) k--; // 考虑 0
    T res = 0;
    for (int i = 0; i < m; i++) if (k >> i & 1) res ^= b[i];
    return (k < (1LL << m)) ? res : -1;
  }
  void merge(const Basis &other) {
    for (int i = 63; i >= 0; i--) if (other.base[i]) insert(other.base[i]);
  }
};
