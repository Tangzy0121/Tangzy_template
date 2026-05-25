// 杜教筛 (Du Jiao Sieve)
// 用于求积性函数前缀和, O(n^{2/3})
// S_f(n) = H(n) - sum_{i=2}^{n} g(i) * S_f(n/i)
// Category: 03_Math

namespace DuSieve {
  using i64 = long long;
  const int N = 5000000;

  vector<int> primes, mu, phi;
  vector<i64> pre_mu, pre_phi;
  vector<bool> is_composite;
  unordered_map<i64, i64> mp_mu, mp_phi;

  void init(int n = N) {
    mu.resize(n + 1); phi.resize(n + 1);
    pre_mu.resize(n + 1); pre_phi.resize(n + 1);
    is_composite.resize(n + 1);
    mu[1] = phi[1] = 1;
    for (int i = 2; i <= n; i++) {
      if (!is_composite[i]) {
        primes.push_back(i);
        mu[i] = -1; phi[i] = i - 1;
      }
      for (int p : primes) {
        if (i * p > n) break;
        is_composite[i * p] = true;
        if (i % p == 0) {
          mu[i * p] = 0;
          phi[i * p] = phi[i] * p;
          break;
        }
        mu[i * p] = -mu[i];
        phi[i * p] = phi[i] * (p - 1);
      }
    }
    for (int i = 1; i <= n; i++) {
      pre_mu[i] = pre_mu[i - 1] + mu[i];
      pre_phi[i] = pre_phi[i - 1] + phi[i];
    }
  }

  i64 get_mu(i64 n) {
    if (n < N) return pre_mu[n];
    if (mp_mu.count(n)) return mp_mu[n];
    i64 ans = 1; // sum_{i=1}^n g(i) * S(n/i), g=1 => h=eps, H(n)=1
    for (i64 l = 2, r; l <= n; l = r + 1) {
      r = n / (n / l);
      ans -= (r - l + 1) * get_mu(n / l);
    }
    return mp_mu[n] = ans;
  }

  i64 get_phi(i64 n) {
    if (n < N) return pre_phi[n];
    if (mp_phi.count(n)) return mp_phi[n];
    i64 ans = n * (n + 1) / 2; // H(n) = n(n+1)/2 when g=1, h=id
    for (i64 l = 2, r; l <= n; l = r + 1) {
      r = n / (n / l);
      ans -= (r - l + 1) * get_phi(n / l);
    }
    return mp_phi[n] = ans;
  }
}
