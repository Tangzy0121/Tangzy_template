// 高精度整数 (BigInt)
// Category: 数据结构 (Data Structures)

struct BigInt {
  static const int BASE = 1000000000;
  static const int DIGITS = 9;
  vector<int> a;
  bool sign; // true = non-negative
  BigInt() : sign(true) {}
  BigInt(long long v) { *this = v; }
  BigInt(const string &s) { read(s); }
  void operator=(long long v) {
    sign = true;
    if (v < 0) sign = false, v = -v;
    a.clear();
    for (; v > 0; v /= BASE) a.push_back(v % BASE);
  }
  BigInt operator+(const BigInt &b) const {
    if (sign == b.sign) {
      BigInt res = b;
      for (int i = 0, carry = 0; i < max((int)a.size(), (int)b.a.size()) || carry; i++) {
        if (i == (int)res.a.size()) res.a.push_back(0);
        res.a[i] += carry + (i < (int)a.size() ? a[i] : 0);
        carry = res.a[i] >= BASE;
        if (carry) res.a[i] -= BASE;
      }
      return res;
    }
    return *this - (-b);
  }
  BigInt operator-() const {
    BigInt res = *this;
    if (!a.empty()) res.sign = !sign;
    return res;
  }
  BigInt operator-(const BigInt &b) const {
    if (sign != b.sign) return *this + (-b);
    if (abs() < b.abs()) return -(b - *this);
    BigInt res = *this;
    for (int i = 0, carry = 0; i < (int)b.a.size() || carry; i++) {
      res.a[i] -= carry + (i < (int)b.a.size() ? b.a[i] : 0);
      carry = res.a[i] < 0;
      if (carry) res.a[i] += BASE;
    }
    res.trim();
    return res;
  }
  BigInt operator*(const BigInt &b) const {
    BigInt res;
    res.a.resize(a.size() + b.a.size());
    for (int i = 0; i < (int)a.size(); i++) {
      long long carry = 0;
      for (int j = 0; j < (int)b.a.size() || carry; j++) {
        long long cur = res.a[i + j] + carry + (long long)a[i] * (j < (int)b.a.size() ? b.a[j] : 0);
        res.a[i + j] = cur % BASE;
        carry = cur / BASE;
      }
    }
    res.sign = sign == b.sign;
    res.trim();
    return res;
  }
  BigInt operator/(int v) const {
    BigInt res = *this;
    long long rem = 0;
    for (int i = (int)a.size() - 1; i >= 0; i--) {
      long long cur = a[i] + rem * BASE;
      res.a[i] = cur / v;
      rem = cur % v;
    }
    res.trim();
    return res;
  }
  int operator%(int v) const {
    long long rem = 0;
    for (int i = (int)a.size() - 1; i >= 0; i--) {
      rem = (a[i] + rem * BASE) % v;
    }
    return rem * (sign ? 1 : -1);
  }
  BigInt abs() const { BigInt res = *this; res.sign = true; return res; }
  bool operator<(const BigInt &b) const {
    if (sign != b.sign) return sign < b.sign;
    if (a.size() != b.a.size()) return (a.size() < b.a.size()) ^ !sign;
    for (int i = (int)a.size() - 1; i >= 0; i--)
      if (a[i] != b.a[i]) return (a[i] < b.a[i]) ^ !sign;
    return false;
  }
  bool operator==(const BigInt &b) const {
    return sign == b.sign && a == b.a;
  }
  void trim() {
    while (!a.empty() && !a.back()) a.pop_back();
    if (a.empty()) sign = true;
  }
  void read(const string &s) {
    sign = true; a.clear();
    int pos = 0;
    while (pos < (int)s.size() && (s[pos] == '-' || s[pos] == '+')) {
      if (s[pos] == '-') sign = !sign;
      pos++;
    }
    for (int i = (int)s.size() - 1; i >= pos; i -= DIGITS) {
      int x = 0;
      for (int j = max(pos, i - DIGITS + 1); j <= i; j++) x = x * 10 + s[j] - '0';
      a.push_back(x);
    }
    trim();
  }
  friend ostream& operator<<(ostream &os, const BigInt &bi) {
    if (!bi.sign) os << '-';
    if (bi.a.empty()) os << 0;
    else {
      os << bi.a.back();
      for (int i = (int)bi.a.size() - 2; i >= 0; i--)
        os << setw(DIGITS) << setfill('0') << bi.a[i];
    }
    return os;
  }
};
