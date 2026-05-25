// ============================================================
// Category: 数学 (Mathematics)
// Template: 取模类 (Modular Arithmetic) - 模数类 (ModInt)
// Description: 取模类 (Modular Arithmetic) - 模数类 (ModInt)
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


template<unsigned_integral U, U P>
struct ModIntBase {
  public:
  constexpr ModIntBase() : x(0) {}
  template<unsigned_integral T>
  constexpr ModIntBase(T x_) : x(x_ % mod()) {}
  template<signed_integral T>
  constexpr ModIntBase(T x_) {
    using S = make_signed_t<U>;
    S v = x_ % S(mod());
    if (v < 0) {
      v += mod();
    }
    x = v;
  }

  constexpr static U mod() {
    return P;
  }

  constexpr U val() const {
    return x;
  }

  constexpr ModIntBase operator-() const {
    ModIntBase res;
    res.x = (x == 0 ? 0 : mod() - x);
    return res;
  }

  constexpr ModIntBase inv() const {
    auto v = invGcd(x, mod());
    assert(v.first == 1);
    return v.second;
  }

  constexpr ModIntBase &operator*=(const ModIntBase &rhs) & {
    x = mulMod<mod()>(x, rhs.val());
    return *this;
  }
  constexpr ModIntBase &operator+=(const ModIntBase &rhs) & {
    x += rhs.val();
    if (x >= mod()) {
      x -= mod();
    }
    return *this;
  }
  constexpr ModIntBase &operator-=(const ModIntBase &rhs) & {
    x -= rhs.val();
    if (x >= mod()) {
      x += mod();
    }
    return *this;
  }
  constexpr ModIntBase &operator/=(const ModIntBase &rhs) & {
    return *this *= rhs.inv();
  }

  friend constexpr ModIntBase operator*(ModIntBase lhs, const ModIntBase &rhs) {
    lhs *= rhs;
    return lhs;
  }
  friend constexpr ModIntBase operator+(ModIntBase lhs, const ModIntBase &rhs) {
    lhs += rhs;
    return lhs;
  }
  friend constexpr ModIntBase operator-(ModIntBase lhs, const ModIntBase &rhs) {
    lhs -= rhs;
    return lhs;
  }
  friend constexpr ModIntBase operator/(ModIntBase lhs, const ModIntBase &rhs) {
    lhs /= rhs;
    return lhs;
  }

  friend constexpr istream &operator>>(istream &is, ModIntBase &a) {
    i64 i;
    is >> i;
    a = i;
    return is;
  }
  friend constexpr ostream &operator<<(ostream &os, const ModIntBase &a) {
    return os << a.val();
  }

  friend constexpr bool operator==(const ModIntBase &lhs, const ModIntBase &rhs) {
    return lhs.val() == rhs.val();
  }
  friend constexpr strong_ordering operator<=>(const ModIntBase &lhs, const ModIntBase &rhs) {
    return lhs.val() <=> rhs.val();
  }

  private:
  U x;
};

template<u32 P>
using ModInt = ModIntBase<u32, P>;
template<u64 P>
using ModInt64 = ModIntBase<u64, P>;

struct Barrett {
  public:
  Barrett(u32 m_) : m(m_), im((u64)(-1) / m_ + 1) {}

  constexpr u32 mod() const {
    return m;
  }

  constexpr u32 mul(u32 a, u32 b) const {
    u64 z = a;
    z *= b;

    u64 x = u64((u128(z) * im) >> 64);

    u32 v = u32(z - x * m);
    if (m <= v) {
      v += m;
    }
    return v;
  }

  private:
  u32 m;
  u64 im;
};

template<u32 Id>
struct DynModInt {
  public:
  constexpr DynModInt() : x(0) {}
  template<unsigned_integral T>
  constexpr DynModInt(T x_) : x(x_ % mod()) {}
  template<signed_integral T>
  constexpr DynModInt(T x_) {
    int v = x_ % int(mod());
    if (v < 0) {
      v += mod();
    }
    x = v;
  }

  constexpr static void setMod(u32 m) {
    bt = m;
  }

  static u32 mod() {
    return bt.mod();
  }

  constexpr u32 val() const {
    return x;
  }

  constexpr DynModInt operator-() const {
    DynModInt res;
    res.x = (x == 0 ? 0 : mod() - x);
    return res;
  }

  constexpr DynModInt inv() const {
    auto v = invGcd(x, mod());
    assert(v.first == 1);
    return v.second;
  }

  constexpr DynModInt &operator*=(const DynModInt &rhs) & {
    x = bt.mul(x, rhs.val());
    return *this;
  }
  constexpr DynModInt &operator+=(const DynModInt &rhs) & {
    x += rhs.val();
    if (x >= mod()) {
      x -= mod();
    }
    return *this;
  }
  constexpr DynModInt &operator-=(const DynModInt &rhs) & {
    x -= rhs.val();
    if (x >= mod()) {
      x += mod();
    }
    return *this;
  }
  constexpr DynModInt &operator/=(const DynModInt &rhs) & {
    return *this *= rhs.inv();
  }

  friend constexpr DynModInt operator*(DynModInt lhs, const DynModInt &rhs) {
    lhs *= rhs;
    return lhs;
  }
  friend constexpr DynModInt operator+(DynModInt lhs, const DynModInt &rhs) {
    lhs += rhs;
    return lhs;
  }
  friend constexpr DynModInt operator-(DynModInt lhs, const DynModInt &rhs) {
    lhs -= rhs;
    return lhs;
  }
  friend constexpr DynModInt operator/(DynModInt lhs, const DynModInt &rhs) {
    lhs /= rhs;
    return lhs;
  }

  friend constexpr istream &operator>>(istream &is, DynModInt &a) {
    i64 i;
    is >> i;
    a = i;
    return is;
  }
  friend constexpr ostream &operator<<(ostream &os, const DynModInt &a) {
    return os << a.val();
  }

  friend constexpr bool operator==(const DynModInt &lhs, const DynModInt &rhs) {
    return lhs.val() == rhs.val();
  }
  friend constexpr strong_ordering operator<=>(const DynModInt &lhs, const DynModInt &rhs) {
    return lhs.val() <=> rhs.val();
  }

  private:
  u32 x;
  static Barrett bt;
};

template<u32 Id>
Barrett DynModInt<Id>::bt = 998244353;

using Z = ModInt<998'244'353>;
