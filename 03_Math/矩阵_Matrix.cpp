// 矩阵 (Matrix)
// Category: 数学 (Mathematics)

template<typename T>
struct Matrix {
  int n; vector<vector<T>> a;
  Matrix(int n_) : n(n_), a(n, vector<T>(n)) {}
  Matrix(int n_, const vector<vector<T>> &v) : n(n_), a(v) {}
  Matrix operator*(const Matrix &rhs) const {
    Matrix res(n);
    for (int i = 0; i < n; i++)
    for (int k = 0; k < n; k++)
    if (a[i][k] != 0)
    for (int j = 0; j < n; j++)
    res.a[i][j] += a[i][k] * rhs.a[k][j];
    return res;
  }
  Matrix pow(long long k) const {
    Matrix res(n), base = *this;
    for (int i = 0; i < n; i++) res.a[i][i] = 1;
    for (; k; k >>= 1, base = base * base) if (k & 1) res = res * base;
    return res;
  }
  vector<T>& operator[](int i) { return a[i]; }
  const vector<T>& operator[](int i) const { return a[i]; }
};
