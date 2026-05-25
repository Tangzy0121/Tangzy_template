// 数论杂项 (Miscellaneous Number Theory) - 各类线性逆元 (Modular Inverse Variations)
// Category: 数学 (Mathematics)

// 1~n 的逆元
vector<int> linearInv(int n, int p) {
  vector<int> inv(n + 1, 1);
  for (int i = 2; i <= n; i ++) {
    inv[i] = (long long)(p - p / i) * inv[p % i] % p;
  }
  return inv;
}

template<typename T>
T qpow(T a, T b, T mod) {
  T res = 1;
  for (; b; b >>= 1, a = (long long)a * a % mod) {
    if (b & 1) res = (long long)res * a % mod;
  }
  return res;
}

// 数组逆元 (1-based)
vector<int> arrayInv(const vector<int> &a, int p) {
  int n = a.size() - 1;
  vector<int> s(n + 1), inv(n + 1);
  s[0] = 1;
  for (int i = 1; i <= n; i ++) s[i] = (long long)s[i - 1] * a[i] % p;
  int inv_prod = qpow<long long>(s[n], p - 2, p);
  for (int i = n; i >= 1; i --) {
    inv[i] = (long long)inv_prod * s[i - 1] % p;
    inv_prod = (long long)inv_prod * a[i] % p;
  }
  return inv;
}
