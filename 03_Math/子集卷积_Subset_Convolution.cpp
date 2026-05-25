// 子集卷积 (Subset Convolution)
// Category: 数学 (Mathematics)

template<typename T>
vector<T> subsetConvolution(const vector<T>& a, const vector<T>& b) {
  int n = a.size(), k = __lg(n);
  vector f(k + 1, vector<T>(n, 0));
  vector g(k + 1, vector<T>(n, 0));

  for (int mask = 0; mask < n; mask++) {
    int pc = __builtin_popcount(mask);
    f[pc][mask] = a[mask];
    g[pc][mask] = b[mask];
  }

  for (int i = 0; i <= k; i++) {
    fwtOr(f[i], false);
    fwtOr(g[i], false);
  }

  vector h(k + 1, vector<T>(n, 0));
  for (int i = 0; i <= k; i++) {
    for (int j = 0; j <= i; j++) {
      for (int mask = 0; mask < n; mask++) {
        h[i][mask] += f[j][mask] * g[i - j][mask];
      }
    }
  }

  for (int i = 0; i <= k; i++) fwtOr(h[i], true);

  vector<T> res(n);
  for (int mask = 0; mask < n; mask++) {
    res[mask] = h[__builtin_popcount(mask)][mask];
  }
  return res;
}
