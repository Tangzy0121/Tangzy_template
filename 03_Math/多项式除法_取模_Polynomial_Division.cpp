// ============================================================
// Category: 数学 (Mathematics)
// Template: 多项式除法/取模 (Polynomial Division)
// Description: 多项式除法/取模 (Polynomial Division)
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


vector<Z> polyDiv(const vector<Z>& a, const vector<Z>& b) {
  if (a.size() < b.size()) return {Z(0)};
  int n = a.size(), m = b.size();
  vector<Z> ar = a, br = b;
  reverse(ar.begin(), ar.end());
  reverse(br.begin(), br.end());
  ar.resize(n - m + 1);
  br.resize(n - m + 1);
  auto invBr = polyInv(br, n - m + 1);
  auto q = convolution(ar, invBr);
  q.resize(n - m + 1);
  reverse(q.begin(), q.end());
  return q;
}

vector<Z> polyMod(const vector<Z>& a, const vector<Z>& b) {
  if (a.size() < b.size()) return a;
  auto q = polyDiv(a, b);
  auto bq = convolution(b, q);
  vector<Z> r(b.size() - 1);
  for (int i = 0; i < (int)r.size(); i++) {
    r[i] = (i < (int)a.size() ? a[i] : Z(0))
         - (i < (int)bq.size() ? bq[i] : Z(0));
  }
  while (!r.empty() && r.back() == Z(0)) r.pop_back();
  return r;
}
