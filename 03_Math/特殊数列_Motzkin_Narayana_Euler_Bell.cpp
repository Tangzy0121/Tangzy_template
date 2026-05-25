// 特殊数列: 默慈金数 / 那罗延数 / 欧拉数 / 贝尔数
// Category: 03_Math

// --- 默慈金数 (Motzkin) ---
// M_0=1, M_1=1, M_n = ((2n+1)/(n+2))*M_{n-1} + ((3n-3)/(n+2))*M_{n-2}
// 或  M_n = M_{n-1} + sum_{i=0}^{n-2} M_i * M_{n-2-i}
// 意义: 圆上 n 个点的不相交弦的划分数

// --- 那罗延数 (Narayana) ---
// N(n,k) = (1/k) * C(n, k-1) * C(n-1, k-1)  或  N(n,k) = C(n,k) * C(n,k-1) / n
// 意义: n 个节点的二叉树有 k 个叶子的方案数

// --- 欧拉数 (Eulerian Numbers) ---
// A(n,k) = (k+1) * A(n-1,k) + (n-k) * A(n-1,k-1)
// A(0,0)=1, A(n,0)=1, A(n,n)=0
// 意义: {1..n} 排列中有 k 个上升段的个数
// 第 1 类欧拉数 (Eulerian Numbers of the first kind)
vector<vector<int>> euler1(int n) {
  vector a(n + 1, vector<int>(n + 1));
  a[0][0] = 1;
  for (int i = 1; i <= n; i++) {
    a[i][0] = 1;
    for (int j = 1; j < i; j++)
      a[i][j] = (j + 1) * a[i - 1][j] + (i - j) * a[i - 1][j - 1];
  }
  return a;
}

// --- 贝尔数 (Bell) ---
// B_n: n 元素集合的划分数
// 递推: B_{n+1} = sum_{k=0}^{n} C(n,k) * B_k
// 贝尔三角形: a[0][0] = 1, a[i][0] = a[i-1][i-1], a[i][j] = a[i-1][j-1] + a[i][j-1]
// O(n^2) 求单个 B_n
i64 bell(int n) {
  vector<i64> a(n + 1);
  a[0] = 1;
  for (int i = 1; i < n; i++) {
    a[i] = a[0];
    for (int j = i; j >= 1; j--) a[j - 1] += a[j];
  }
  return a[0];
}
// 也可通过第二类斯特林数: B_n = sum_{k=0}^{n} S2(n,k)
