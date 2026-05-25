// ============================================================
// Category: 数学 (Mathematics)
// Template: 数论基础 (Number Theory Foundations) - 数论完全体 (Comprehensive Math Class)
// Description: 数论基础 (Number Theory Foundations) - 数论完全体 (Comprehensive Math Class)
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


constexpr size_t MAXP = 2E6 + 10;

class Math {
  private:
  using u64 = uint64_t;
  using u128 = __uint128_t;
  struct MgInt {
    inline static u64 n, inv, r2;
    u64 value;
    static u64 reduce(u128 b) { return (b + u128(u64(b) * inv) * n) >> 64; }
    public:
    static void set_modules(u64 m) {
      n = m; r2 = -u128(m) % m; inv = m;
      for (int i = 0; i < 5; ++i) inv *= 2 - m * inv;
      inv = -inv;
    }
    MgInt() : value(0) {}
    MgInt(u64 x) : value(reduce(u128(x) * r2)) {}
    u64 operator*() const {
      u64 y = reduce(value);
      return y >= n ? y - n : y;
    }
    MgInt& operator+=(const MgInt& other) {
      value += other.value - (n << 1);
      value = (int64_t(value) < 0 ? value + (n << 1) : value);
      return *this;
    }
    MgInt& operator-=(const MgInt& other) {
      value -= other.value;
      value = (int64_t(value) < 0 ? value + (n << 1) : value);
      return *this;
    }
    MgInt& operator*=(const MgInt& other) {
      value = reduce(u128(value) * other.value);
      return *this;
    }
    MgInt operator+(const MgInt& other) const { return MgInt(*this) += other; }
    MgInt operator-(const MgInt& other) const { return MgInt(*this) -= other; }
    MgInt operator*(const MgInt& other) const { return MgInt(*this) *= other; }
    bool operator==(const MgInt& other) const {
      u64 x = (value >= n ? value - n : value), y = (other.value >= n ? other.value - n : other.value);
      return x == y;
    }
    bool operator!=(const MgInt& other) const { return !(*this == other); }
    MgInt pow(u64 exp) const {
      MgInt result(1), base = *this;
      for (; exp; exp >>= 1, base *= base) if (exp & 1) result *= base;
      return result;
    }
  };
  static u64 rand() {
    static mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());
    return rnd();
  }
  size_t N;
  vector<u64> min_prime, phi_table;
  u64 pollard_rho(u64 n) {
    MgInt::set_modules(n);
    MgInt x0 = 2, c = rand() % (n - 1) + 1, y = x0;
    for (u64 limit = 1;; limit <<= 1) {
      MgInt prod = 1, x = y;
      for (u64 step = 0; step < limit; step++) {
        if ((step & 63) == 0) {
          u64 g = gcd(*prod, n);
          if (g > 1) return g;
        }
        y = y * y + c; prod *= x - y;
        if (prod == 0) return n;
      }
      u64 g = gcd(*prod, n); if (g > 1) return g;
    }
    return n;
  }
  bool miller_rabin(const vector<u64>& tester, u64 p) {
    u64 d = p - 1, s = 0; for (; d % 2 == 0; d /= 2, s++);
    MgInt::set_modules(p); MgInt one(1), target(p - 1);
    for (auto a : tester) {
      MgInt cur = MgInt(a).pow(d); if (cur == one) continue;
      for (u64 i = 0; i <= s && cur != target; i++, cur *= cur);
      if (cur != target) return false;
    }
    return true;
  };
  vector<pair<u64, unsigned>> factorize_by_euler(u64 x) {
    vector<pair<u64, unsigned>> factors;
    while (x > 1) {
      u64 p = min_prime[x]; unsigned exponent = 0;
      while (x % p == 0) {
        exponent++;
        x /= p;
      }
      factors.emplace_back(p, exponent);
    }
    return factors;
  }
  public:
  struct Phi {
    Math& host;
    size_t operator[](size_t x) {
      if (x <= host.N) return host.phi_table[x];
      size_t res = x;
      for (auto p : host.primes) {
        if (p * p > x) break;
        if (x % p == 0) {
          res = res / p * (p - 1);
          while (x % p == 0) x /= p;
        }
      }
      if (x > 1) res = res / x * (x - 1);
      return res;
    }
    template <typename T> static T mod(T x, T p) { return x >= p ? x % p + p : x; }
    template <typename T> static T qpow(T a, T b, T m) {
      a = mod(a, m); T res = 1;
      for (; b; b >>= 1, a = mod(a * a, m)) if (b & 1) res = mod(res * a, m);
      return res;
    }
  } phi;
  vector<u64> primes;
  Math(size_t n) : N(n), min_prime(n + 1), phi({*this}), phi_table(n + 1) {
    phi_table[1] = 1;
    for (u64 i = 2; i <= N; ++i) {
      if (min_prime[i] == 0) {
        min_prime[i] = i;
        phi_table[i] = i - 1;
        primes.push_back(i);
      }
      for (auto p : primes) {
        if (p > min_prime[i] || i * p > N) break;
        min_prime[i * p] = p;
        phi_table[i * p] = phi_table[i] * (p - (min_prime[i] != p));
      }
    }
  }
  bool test(u64 p) {
    if (p <= N) return min_prime[p] == p;
    if (p % 2 == 0 || p < 2) return p == 2;
    if (p < UINT_MAX) return miller_rabin({2, 7, 61}, p);
    return miller_rabin({2, 325, 9375, 28178, 450775, 9780504, 1795265022}, p);
  }
  vector<pair<u64, unsigned>> factorize(u64 n) {
    if (n <= N) return factorize_by_euler(n);
    vector<pair<u64, unsigned>> factors;
    for (u64 i = 0; i < min(primes.size(), size_t(100)); i++) {
      if (n % primes[i] == 0) {
        unsigned exponent = 0;
        while (n % primes[i] == 0) {
          exponent++;
          n /= primes[i];
        }
        factors.emplace_back(primes[i], exponent);
      }
    }
    if (n == 1) return factors;
    if (test(n)) {
      factors.emplace_back(n, 1);
      return factors;
    }
    vector<u64> factor;
    auto dfs = [&](auto& self, u64 n) {
      if (n <= N) {
        for (auto [p, _] : factorize_by_euler(n)) factor.push_back(p);
        return;
      }
      u64 p = pollard_rho(n); while (p == n) p = pollard_rho(n);
      if (test(p)) factor.push_back(p); else self(self, p);
      u64 q = n / p; while (q % p == 0) q /= p;
      if (q == 1) return;
      if (test(q)) factor.push_back(q); else self(self, q);
    };
    dfs(dfs, n);
    sort(factor.begin(), factor.end()); factor.erase(unique(factor.begin(), factor.end()), factor.end());
    for (auto p : factor) {
      unsigned exponent = 0; while (n % p == 0) {
        exponent++;
        n /= p;
      }
      factors.emplace_back(p, exponent);
    }
    return factors;
  }
  vector<u64> get_divisors(u64 n) {
    vector<u64> divisors{1};
    for (auto [p, c] : factorize(n)) {
      int sz = divisors.size();
      for (int i = 0; i < sz; i++) {
        u64 cur = divisors[i];
        for (unsigned j = 0; j < c; j++) {
          cur *= p;
          divisors.push_back(cur);
        }
      }
    }
    sort(divisors.begin(), divisors.end()); return divisors;
  }
  vector<int> linear_sieve_tau() {
    vector<int> min_prime_cnt(N + 1), tau(N + 1, 1);
    for (u64 i = 2; i <= N; ++i) {
      if (min_prime[i] == i) {
        min_prime_cnt[i] = 1;
        tau[i] = 2;
      }
      for (auto p : primes) {
        u64 x = i * p; if (p > min_prime[i] || x > N) break;
        min_prime_cnt[x] = p == min_prime[i] ? min_prime_cnt[i] + 1 : 1;
        tau[x] = tau[i] / (min_prime_cnt[i] + 1) * (min_prime_cnt[x] + 1);
      }
    }
    return tau;
  }
  vector<u64> calc_sigma(u64 n) {
    vector<u64> min_prime_sum(n + 1), sigma(n + 1, 1);
    for (u64 i = 2; i <= n; i++) {
      if (min_prime[i] == i) {
        min_prime_sum[i] = i + 1;
        sigma[i] = i + 1;
      }
      for (u64 p : primes) {
        u64 x = i * p; if (p > min_prime[i] || x > n) break;
        if (min_prime[i] == p) {
          min_prime_sum[x] = min_prime_sum[i] * p + 1;
          sigma[x] = sigma[i] / min_prime_sum[i] * min_prime_sum[x];
        }
        else {
          min_prime_sum[x] = p + 1;
          sigma[x] = sigma[i] * min_prime_sum[x];
        }
      }
    }
    return sigma;
  }
};
