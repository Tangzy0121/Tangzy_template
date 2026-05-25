// 数论基础 (Number Theory Foundations) - 质因数分解 (Prime Factorization)
// Category: 数学 (Mathematics)

// 1. 预处理不同质因子
constexpr int MX = 1000001;
vector<int> prime_factors[MX];
void init_prime_factors() {
  for (int i = 2; i < MX; i++) {
    if (prime_factors[i].empty()) {
      for (int j = i; j < MX; j += i) prime_factors[j].push_back(i);
    }
  }
}

// 2. 基于 LPF 的 O(log x) 分解
int lpf[MX];
void init_lpf() {
  for (int i = 2; i < MX; i++) {
    if (lpf[i] == 0) {
      for (int j = i; j < MX; j += i) if (lpf[j] == 0) lpf[j] = i;
    }
  }
}
vector<pair<int, int>> prime_factorization(int x) {
  vector<pair<int, int>> res;
  while (x > 1) {
    int p = lpf[x], e = 0;
    while (x % p == 0) {
      x /= p;
      e++;
    }
    res.emplace_back(p, e);
  }
  return res;
}
