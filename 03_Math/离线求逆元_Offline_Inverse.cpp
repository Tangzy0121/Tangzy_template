// 离线求逆元 (Offline Modular Inverse)
// O(n) 前缀后缀积法: 求 a[0..n-1] 中每个数的逆元 (模 p)
// 也支持批量求连续整数 1..n 的逆元
// Category: 03_Math

template<typename T>
vector<T> array_inv(const vector<T> &a) {
  int n = a.size();
  vector<T> pre(n + 1), suf(n + 1);
  pre[0] = T(1);
  for (int i = 0; i < n; i++) pre[i + 1] = pre[i] * a[i];
  suf[n] = T(1);
  for (int i = n - 1; i >= 0; i--) suf[i] = suf[i + 1] * a[i];
  T inv_all = T(1) / pre[n]; // 总积的逆元
  vector<T> res(n);
  for (int i = 0; i < n; i++)
    res[i] = pre[i] * suf[i + 1] * inv_all;
  return res;
}

// O(n) 线性求 1..n 所有数的逆元
template<typename T>
vector<T> linear_inv(int n) {
  vector<T> inv(n + 1);
  inv[1] = T(1);
  for (int i = 2; i <= n; i++)
    inv[i] = T(0) - T(T::mod() / i) * inv[T::mod() % i];
  return inv;
}
