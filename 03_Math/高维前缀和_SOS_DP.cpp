// 高维前缀和 / 快速莫比乌斯变换 (SOS DP / FMT)
// Dirichlet 前缀和: s[i] = sum over d|i of f[d]
// 超集和: s[mask] = sum over sub subset-of mask of f[sub]
// Category: 03_Math

// 子集前缀和 (Zeta Transform): for each bit, add from sub to super
template<typename T>
void subset_sum(vector<T> &f) {
  int n = f.size();
  for (int i = 1; i < n; i <<= 1)
    for (int mask = 0; mask < n; mask++)
      if (mask & i) f[mask] += f[mask ^ i];
}

// 超集前缀和: for each bit, add from super to sub
template<typename T>
void superset_sum(vector<T> &f) {
  int n = f.size();
  for (int i = 1; i < n; i <<= 1)
    for (int mask = 0; mask < n; mask++)
      if (mask & i) f[mask ^ i] += f[mask];
}

// 子集前缀和逆变换 (Mobius Transform)
template<typename T>
void subset_mobius(vector<T> &f) {
  int n = f.size();
  for (int i = 1; i < n; i <<= 1)
    for (int mask = 0; mask < n; mask++)
      if (mask & i) f[mask] -= f[mask ^ i];
}

// Dirichlet 前缀和: f[i] = sum_{d|i} g[d]
template<typename T>
void dirichlet_prefix_sum(vector<T> &f, int limit) {
  static vector<int> primes;
  static vector<bool> isp;
  if (primes.empty()) {
    isp.resize(limit + 1, true);
    for (int i = 2; i <= limit; i++) {
      if (isp[i]) primes.push_back(i);
      for (int p : primes) {
        if (i * p > limit) break;
        isp[i * p] = false;
        if (i % p == 0) break;
      }
    }
  }
  for (int p : primes) {
    for (int j = 1; j * p <= limit; j++) {
      f[j * p] += f[j];
    }
  }
}

// Dirichlet 后缀和: f[i] = sum_{i|d} g[d] (倍数前缀和)
template<typename T>
void dirichlet_suffix_sum(vector<T> &f, int limit) {
  static vector<int> primes;
  static vector<bool> isp;
  if (primes.empty()) {
    isp.resize(limit + 1, true);
    for (int i = 2; i <= limit; i++) {
      if (isp[i]) primes.push_back(i);
      for (int p : primes) {
        if (i * p > limit) break;
        isp[i * p] = false;
        if (i % p == 0) break;
      }
    }
  }
  for (int p : primes) {
    for (int j = limit / p; j >= 1; j--) {
      f[j] += f[j * p];
    }
  }
}
