// 快速沃尔什变换 (FWT)
// Category: 数学 (Mathematics)

template<typename T>
void fwt_or(vector<T> &a, bool invert) {
  int n = a.size();
  for (int len = 1; len < n; len <<= 1)
  for (int i = 0; i < n; i += len * 2)
  for (int j = 0; j < len; j++)
  if (invert) a[i + j + len] -= a[i + j];
  else a[i + j + len] += a[i + j];
}
template<typename T>
void fwt_and(vector<T> &a, bool invert) {
  int n = a.size();
  for (int len = 1; len < n; len <<= 1)
  for (int i = 0; i < n; i += len * 2)
  for (int j = 0; j < len; j++)
  if (invert) a[i + j] -= a[i + j + len];
  else a[i + j] += a[i + j + len];
}
template<typename T>
void fwt_xor(vector<T> &a, bool invert) {
  int n = a.size();
  for (int len = 1; len < n; len <<= 1)
  for (int i = 0; i < n; i += len * 2)
  for (int j = 0; j < len; j++) {
    T u = a[i + j], v = a[i + j + len];
    a[i + j] = u + v; a[i + j + len] = u - v;
  }
  if (invert) { T inv = T(1) / T(n);
    for (auto &x : a) x *= inv;
  }
}
