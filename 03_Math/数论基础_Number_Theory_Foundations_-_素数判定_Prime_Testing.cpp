// 数论基础 (Number Theory Foundations) - 素数判定 (Prime Testing)
// Category: 数学 (Mathematics)

// 试除法 O(sqrt(n))
bool is_prime(long long n) {
  if (n < 2) return false;
  for (long long i = 2; i * i <= n; i++) if (n % i == 0) return false;
  return true;
}

// 线性筛模板 (预处理)
vector<int> minp, primes;
void sieve(int n) {
  minp.assign(n + 1, 0); primes.clear();
  for (int i = 2; i <= n; i++) {
    if (minp[i] == 0) {
      minp[i] = i;
      primes.push_back(i);
    }
    for (auto p : primes) {
      if (i * p > n) break;
      minp[i * p] = p;
      if (p == minp[i]) break;
    }
  }
}
bool isPrime(int n) { return minp[n] == n; }
