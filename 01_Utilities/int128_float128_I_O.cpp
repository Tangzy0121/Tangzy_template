// ============================================================
// Category: 杂类 (Utilities)
// Template: int128 / float128 I/O
// Description: int128 / float128 I/O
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


using i128 = __int128;
using u128 = unsigned __int128;
using f128 = __float128;

// ======== int128 / uint128 I/O ========
template <typename T>
requires is_same_v<T, i128> || is_same_v<T, u128>
ostream& operator<<(ostream& os, T n) {
  if (n == 0) return os << "0";
  string s;
  bool neg = false;
  u128 abs_n = n;
  if constexpr (is_same_v<T, i128>) {
    if (n < 0) { neg = true; abs_n = -n; }
  }
  while (abs_n > 0) {
    s += char('0' + (abs_n % 10));
    abs_n /= 10;
  }
  if (neg) s += '-';
  reverse(s.begin(), s.end());
  return os << s;
}

template <typename T>
requires is_same_v<T, i128> || is_same_v<T, u128>
istream& operator>>(istream& is, T& n) {
  string s;
  if (is >> s) {
    n = 0;
    bool neg = false;
    size_t i = 0;
    if constexpr (is_same_v<T, i128>) {
      if (!s.empty() && s[0] == '-') { neg = true; i = 1; }
    }
    for (; i < s.size(); ++i) {
      if (s[i] >= '0' && s[i] <= '9')
        n = n * 10 + (s[i] - '0');
      else break;
    }
    if (neg) n = -n;
  }
  return is;
}

i128 stoi128(const string &s) {
  i128 n = 0;
  for (char c : s) n = n * 10 + (c - '0');
  return n;
}

// ======== float128 I/O (需要 -lquadmath) ========
ostream& operator<<(ostream& os, f128 val) {
  char buf[128];
  quadmath_snprintf(buf, sizeof(buf), "%.20Qf", val);
  return os << buf;
}

istream& operator>>(istream& is, f128& val) {
  string s;
  if (is >> s) {
    val = strtoflt128(s.c_str(), nullptr);
  }
  return is;
}

// ======== 配套工具函数 ========
i128 sqrti128(i128 n) {
  i128 lo = 0, hi = i128(1) << 60;
  while (lo < hi) {
    i128 x = (lo + hi + 1) / 2;
    if (x * x <= n) lo = x; else hi = x - 1;
  }
  return lo;
}

i128 gcdi128(i128 a, i128 b) {
  while (b) { a %= b; swap(a, b); }
  return a;
}
