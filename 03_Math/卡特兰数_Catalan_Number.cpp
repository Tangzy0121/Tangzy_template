// 卡特兰数 (Catalan Number)
// Category: 数学 (Mathematics)

// 前 n 项卡特兰数 (模质数)
vector<Z> catalan(int n) {
  vector<Z> C(n + 1); C[0] = 1;
  for (int i = 0; i < n; i++) C[i+1] = C[i] * (4*i + 2) / (i + 2);
  return C;
}
// 递推: C_{n+1} = sum_{i=0}^n C_i * C_{n-i}, C_0 = 1
// 通项: C_n = C(2n, n) / (n+1)
