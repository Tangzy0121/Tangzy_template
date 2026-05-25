// Min25 筛
// Category: 数学 (Mathematics)

template<typename T>
struct Min25 {
  using i64 = long long;
  i64 n, sqrtN;
  vector<T> sum1, sum2;
  vector<i64> w;
  vector<int> id1, id2;

  Min25(i64 n) : n(n), sqrtN(sqrtl(n)) {
    sum1.resize(sqrtN + 1); sum2.resize(sqrtN + 1);
    w.resize(2 * sqrtN + 5);
    id1.resize(sqrtN + 1); id2.resize(sqrtN + 1);
  }

  void sieve() {
    vector<int> primes;
    vector<bool> isP(sqrtN + 1, true);
    isP[0] = isP[1] = false;
    for (int i = 2; i <= sqrtN; i++) {
      if (isP[i]) primes.push_back(i);
      for (int p : primes) {
        if ((i64)i * p > sqrtN) break;
        isP[i * p] = false;
        if (i % p == 0) break;
      }
    }
    for (int i = 1; i <= sqrtN; i++) {
      sum1[i] = sum1[i - 1] + T(i);
      sum2[i] = sum2[i - 1] + T(i) * T(i);
    }
  }

  int id(i64 x) { return x <= sqrtN ? id1[x] : id2[n / x]; }

  i64 primeCount() {
    int m = 0;
    for (i64 l = 1, r; l <= n; l = r + 1) {
      r = n / (n / l);
      w[++m] = n / l;
      if (w[m] <= sqrtN) id1[w[m]] = m;
      else id2[n / w[m]] = m;
    }
    vector<T> g(2 * sqrtN + 5);
    for (int i = 1; i <= m; i++) g[i] = T(w[i] - 1);

    for (int i = 2; (i64)i * i <= n; i++) {
      if (g[id(i)] == g[id(i - 1)]) continue;
      for (int j = m; w[j] >= (i64)i * i; j--) {
        g[j] -= g[id(w[j] / i)] - g[id(i - 1)];
      }
    }
    return (i64)g[id(n)];
  }
};
