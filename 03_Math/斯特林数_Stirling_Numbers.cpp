// ============================================================
// Category: 数学 (Mathematics)
// Template: 斯特林数 (Stirling Numbers)
// Description: 斯特林数 (Stirling Numbers)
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


struct Stirling {
  static vector<vector<Z>> s2(int n) {
    vector dp(n + 1, vector<Z>(n + 1, 0));
    dp[0][0] = 1;
    for (int i = 1; i <= n; i++)
      for (int k = 1; k <= i; k++)
        dp[i][k] = dp[i - 1][k - 1] + dp[i - 1][k] * Z(k);
    return dp;
  }

  static vector<vector<Z>> s1(int n) {
    vector dp(n + 1, vector<Z>(n + 1, 0));
    dp[0][0] = 1;
    for (int i = 1; i <= n; i++)
      for (int k = 1; k <= i; k++)
        dp[i][k] = dp[i - 1][k - 1] + dp[i - 1][k] * Z(i - 1);
    return dp;
  }

  static vector<Z> s2Row(int n) {
    vector<Z> fac(n + 1, 1), invf(n + 1, 1);
    for (int i = 1; i <= n; i++) fac[i] = fac[i - 1] * Z(i);
    invf[n] = fac[n].inv();
    for (int i = n; i >= 1; i--) invf[i - 1] = invf[i] * Z(i);
    vector<Z> a(n + 1), b(n + 1);
    for (int i = 0; i <= n; i++) {
      a[i] = Z(i).pow(n) * invf[i];
      b[i] = (i & 1) ? -invf[i] : invf[i];
    }
    return convolution(a, b);
  }

  static Z bell(int n) {
    auto row = s2Row(n); Z ans = 0;
    for (int k = 0; k <= n; k++) ans += row[k];
    return ans;
  }
};
