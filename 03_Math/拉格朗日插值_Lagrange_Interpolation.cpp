// 拉格朗日插值 (Lagrange Interpolation)
// Category: 数学 (Mathematics)

template<typename T>
T lagrange(const vector<int> &xs, const vector<T> &ys, int k) {
  T res = 0; int n = (int)xs.size();
  for (int i = 0; i < n; i++) {
    T num = ys[i], den = 1;
    for (int j = 0; j < n; j++) if (i != j) {
      num *= (k - xs[j]); den *= (xs[i] - xs[j]);
    }
    res += num / den;
  }
  return res;
}
// 优化: 当 xs 是连续整数 [0,n-1] 时, 预处理 fac/invfac 可 O(n)
