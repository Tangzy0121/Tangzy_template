// ============================================================
// Category: 字符串 (Strings)
// Template: 最小表示法 (Duval / Lyndon 分解)
// Description: 最小表示法 (Duval / Lyndon 分解)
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


int minimal_rotation(const string &s) {
  int n = s.size(), i = 0, j = 1, k = 0;
  while (i < n && j < n && k < n) {
    char a = s[(i + k) % n], b = s[(j + k) % n];
    if (a == b) k++;
    else { if (a > b) i = i + k + 1; else j = j + k + 1;
    if (i == j) i++; k = 0; }
  }
  return min(i, j);
}
