// ============================================================
// Category: 数学 (Mathematics)
// Template: 卡特兰数 (Catalan Number)
// Description: C_n = \frac{1}{n+1}\binom{2n}{n} = \binom{2n}{n} - \binom{2n}{n-1}。 应用：合法括号序列、出栈序列、凸多边形三角划分、二叉搜索树个数等。 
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


// 前 n 项卡特兰数 (模质数)
vector<Z> catalan(int n) {
  vector<Z> C(n + 1); C[0] = 1;
  for (int i = 0; i < n; i++) C[i+1] = C[i] * (4*i + 2) / (i + 2);
  return C;
}
// 递推: C_{n+1} = sum_{i=0}^n C_i * C_{n-i}, C_0 = 1
// 通项: C_n = C(2n, n) / (n+1)
