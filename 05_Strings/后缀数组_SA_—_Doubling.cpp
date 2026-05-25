// ============================================================
// Category: 字符串 (Strings)
// Template: 后缀数组 (SA — Doubling)
// Description: 后缀数组 (SA — Doubling)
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


struct SA {
  int n; vector<int> sa, rank, height;
  SA(const string &s) : n(s.size()), sa(n), rank(n), height(n) {
    vector<int> cnt(max(n, 256));
    for (int i = 0; i < n; i++) cnt[rank[i] = s[i]]++;
    for (int i = 1; i < (int)cnt.size(); i++) cnt[i] += cnt[i - 1];
    for (int i = n - 1; i >= 0; i--) sa[--cnt[rank[i]]] = i;
    for (int k = 1; k < n; k *= 2) {
      vector<int> tmp(n); int p = 0;
      for (int i = n - k; i < n; i++) tmp[p++] = i;
      for (int i = 0; i < n; i++) if (sa[i] >= k) tmp[p++] = sa[i] - k;
      fill(cnt.begin(), cnt.end(), 0);
      for (int i = 0; i < n; i++) cnt[rank[i]]++;
      for (int i = 1; i < (int)cnt.size(); i++) cnt[i] += cnt[i - 1];
      for (int i = n - 1; i >= 0; i--) sa[--cnt[rank[tmp[i]]]] = tmp[i];
      auto old = rank; rank[sa[0]] = 0; p = 0;
      for (int i = 1; i < n; i++) {
        bool same = old[sa[i]] == old[sa[i - 1]]
        && (sa[i] + k < n ? old[sa[i] + k] : -1) == (sa[i - 1] + k < n ? old[sa[i - 1] + k] : -1);
        rank[sa[i]] = same ? p : ++p;
      }
      if (++p == n) break;
    }
    for (int i = 0, k = 0; i < n; i++) {
      if (rank[i] == 0) continue;
      if (k) k--;
      int j = sa[rank[i] - 1];
      while (i + k < n && j + k < n && s[i + k] == s[j + k]) k++;
      height[rank[i]] = k;
    }
  }
  int lcp(int i, int j) {
    if (i == j) return n - i;
    int ri = rank[i], rj = rank[j];
    if (ri > rj) swap(ri, rj);
    return *min_element(height.begin() + ri + 1, height.begin() + rj + 1); // 配合 RMQ 优化至 O(1)
  }
};
