// 多项式全家桶 (Polynomial Family)
// 包含: 逆, ln, exp, sqrt, pow 的牛顿迭代实现
// 需要: NTT 卷积 (依赖多项式_NTT 中的 convolution)
// Category: 03_Math

// polyInv: A * B = 1 (mod x^n), Newton: B_{2k} = B_k * (2 - A * B_k)
template<typename T>
vector<T> polyInv(const vector<T> &a, int n = -1) {
  if (n == -1) n = a.size();
  vector<T> res = {T(1) / a[0]};
  for (int m = 1; m < n; m <<= 1) {
    vector<T> f(a.begin(), a.begin() + min(a.size(), 2 * m));
    vector<T> g = res; g.resize(2 * m);
    f = convolution(f, convolution(g, g));
    res.resize(2 * m);
    for (int i = 0; i < 2 * m; i++)
      res[i] = T(2) * res[i] - f[i];
  }
  res.resize(n);
  return res;
}

// polyDerivative: A' = sum_{i} (i+1) * a_{i+1} * x^i
template<typename T>
vector<T> polyDeriv(vector<T> a) {
  if (a.empty()) return {};
  for (int i = 0; i + 1 < (int)a.size(); i++)
    a[i] = a[i + 1] * T(i + 1);
  a.pop_back();
  return a;
}

// polyIntegral: \int A = sum_{i} a_i / (i+1) * x^{i+1}
template<typename T>
vector<T> polyIntegr(vector<T> a) {
  a.push_back(T(0));
  for (int i = (int)a.size() - 1; i > 0; i--)
    a[i] = a[i - 1] / T(i);
  a[0] = T(0);
  return a;
}

// polyLn: ln(A) = \int (A' / A)
template<typename T>
vector<T> polyLn(const vector<T> &a, int n = -1) {
  if (n == -1) n = a.size();
  auto deriv = polyDeriv(a);
  auto inv = polyInv(a, n);
  auto res = polyDeriv(convolution(deriv, inv));
  res.resize(n - 1);
  return polyIntegr(res);
}

// polyExp: B = exp(A), Newton: B_{2k} = B_k * (1 - ln(B_k) + A)
template<typename T>
vector<T> polyExp(const vector<T> &a, int n = -1) {
  if (n == -1) n = a.size();
  vector<T> res = {T(1)};
  for (int m = 1; m < n; m <<= 1) {
    vector<T> f(a.begin(), a.begin() + min(a.size(), 2 * m));
    f.resize(2 * m);
    auto ln_res = polyLn(res, 2 * m);
    for (int i = 0; i < 2 * m; i++) f[i] -= ln_res[i];
    f[0] += T(1);
    res = convolution(res, f);
    res.resize(2 * m);
  }
  res.resize(n);
  return res;
}

// polySqrt: B = sqrt(A), Newton: B_{2k} = (B_k + A / B_k) / 2
template<typename T>
vector<T> polySqrt(const vector<T> &a, int n = -1) {
  if (n == -1) n = a.size();
  // 需要 a[0] 是二次剩余, 这里假设 a[0] = 1
  vector<T> res = {T(1)};
  T inv2 = T(1) / T(2);
  for (int m = 1; m < n; m <<= 1) {
    vector<T> inv = polyInv(res, 2 * m);
    vector<T> f(a.begin(), a.begin() + min(a.size(), 2 * m));
    f.resize(2 * m);
    f = convolution(f, inv);
    for (int i = 0; i < 2 * m; i++)
      res.push_back((res[i] + f[i]) * inv2);
    res.resize(2 * m);
  }
  res.resize(n);
  return res;
}

// polyPow: A^k = exp(k * ln(A))
template<typename T>
vector<T> polyPow(const vector<T> &a, int k, int n = -1) {
  if (n == -1) n = a.size();
  auto ln_a = polyLn(a, n);
  for (auto &x : ln_a) x *= T(k);
  return polyExp(ln_a, n);
}
