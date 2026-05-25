// 莫比乌斯反演
// Category: 数学 (Mathematics)

struct Mobius {
  int n; vector<int> mu, primes, minp;
  Mobius(int n_) : n(n_), mu(n + 1, 1), minp(n + 1) {
    for (int i = 2; i <= n; i++) {
      if (!minp[i]) {
        minp[i] = i;
        mu[i] = -1;
        primes.push_back(i);
      }
      for (int p : primes) {
        if (1LL * i * p > n) break;
        minp[i * p] = p;
        if (i % p == 0) {
          mu[i * p] = 0;
          break;
        }
        mu[i * p] = -mu[i];
      }
    }
  }
};
