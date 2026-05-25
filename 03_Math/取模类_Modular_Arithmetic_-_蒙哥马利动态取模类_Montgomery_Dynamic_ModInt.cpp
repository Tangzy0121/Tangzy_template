// ============================================================
// Category: 数学 (Mathematics)
// Template: 取模类 (Modular Arithmetic) - 蒙哥马利动态取模类 (Montgomery Dynamic ModInt)
// Description: 取模类 (Modular Arithmetic) - 蒙哥马利动态取模类 (Montgomery Dynamic ModInt)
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


struct MInt {
  using u32 = uint32_t;
  using u64 = uint64_t;
  using u128 = __uint128_t;
  public:
  struct MgInt {
    inline static u32 n, inv, r2;
    u32 value;
    static u32 reduce(u64 b) { return (b + u64(u32(b) * inv) * n) >> 32; }

    public:
    static u32 mod() { return n; }
    static void set_mod(u32 m) {
      n = m;
      r2 = -u64(m) % m;
      inv = m;
      for (int i = 0; i < 4; ++i) inv *= 2 - m * inv;
      inv = -inv;
    }

    MgInt() : value(0) {}
    MgInt(u32 x) : value(reduce(u64(x) * r2)) {}

    u32 operator*() const {
      u32 y = reduce(value);
      return y >= n ? y - n : y;
    }

    MgInt& operator+=(const MgInt& other) {
      value += other.value - (n << 1);
      value = ((value >= (n << 1)) ? value + (n << 1) : value);
      return *this;
    }

    MgInt& operator-=(const MgInt& other) {
      value -= other.value;
      value = ((value >= (n << 1)) ? value + (n << 1) : value);
      return *this;
    }

    MgInt& operator*=(const MgInt& other) {
      value = reduce(u64(value) * other.value);
      return *this;
    }

    MgInt operator+(const MgInt& other) const { return MgInt(*this) += other; }
    MgInt operator-(const MgInt& other) const { return MgInt(*this) -= other; }
    MgInt operator*(const MgInt& other) const { return MgInt(*this) *= other; }

    bool operator==(const MgInt& other) const {
      u32 x = (value >= n ? value - n : value);
      u32 y = (other.value >= n ? other.value - n : other.value);
      return x == y;
    }
    bool operator!=(const MgInt& other) const { return !(*this == other); }

    MgInt pow(u32 exp) const {
      MgInt result(1), base = *this;
      for (; exp; exp >>= 1, base *= base) {
        if (exp & 1) result *= base;
      }
      return result;
    }
  };

  MInt() : v(0) {}
  template<typename T>
  MInt(T _v) {
    if (_v < 0) {
      _v %= (int)MgInt::mod();
      _v += MgInt::mod();
    }
    if constexpr (sizeof(T) > 4) v = _v % MgInt::mod();
    else v = _v;
  }
  MInt(MgInt _v) : v(_v) {}

  u32 operator*() const { return *v; }
  MInt operator+() const { return *this; }
  MInt operator-() const { return MInt(0) - *this; }

  MInt& operator+= (const MInt& rhs) {
    v += rhs.v;
    return *this;
  }
  MInt& operator-= (const MInt& rhs) {
    v -= rhs.v;
    return *this;
  }
  MInt& operator*= (const MInt& rhs) {
    v *= rhs.v;
    return *this;
  }
  MInt& operator/= (const MInt& rhs) { return *this *= rhs.inv(); }

  friend MInt operator+ (const MInt& lhs, const MInt& rhs) { return MInt(lhs.v) += rhs; }
  friend MInt operator- (const MInt& lhs, const MInt& rhs) { return MInt(lhs.v) -= rhs; }
  friend MInt operator* (const MInt& lhs, const MInt& rhs) { return MInt(lhs.v) *= rhs; }
  friend MInt operator/ (const MInt& lhs, const MInt& rhs) { return MInt(lhs.v) /= rhs; }
  friend bool operator== (const MInt& lhs, const MInt& rhs) { return lhs.v == rhs.v; }
  friend bool operator!= (const MInt& lhs, const MInt& rhs) { return lhs.v != rhs.v; }

  MInt pow(auto e) const {
    MInt res = 1, x = v;
    for (; e; e >>= 1, x *= x) if (e & 1) res *= x;
    return res;
  }
  MInt inv() const { return pow(MgInt::mod() - 2); }

  friend ostream& operator<< (ostream& os, const MInt& rhs) { return os << (*rhs); }
  friend istream& operator>> (istream& is, MInt& rhs) {
    long long x; is >> x; rhs = MInt(x); return is;
  }
  static void set_mod(int mod) { MgInt::set_mod(mod); }
  private:
  MgInt v;
};
