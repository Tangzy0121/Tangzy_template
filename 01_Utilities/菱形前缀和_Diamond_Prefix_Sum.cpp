// 菱形区域前缀和 / 斜向前缀和 / 等腰直角三角形区域和
// 用于菱形 (Manhattan distance ≤ R) 区域的快速求和
// Category: 杂类 (Utilities)

using i64 = long long;

// 斜向前缀和: pre[i][j] = sum_{x<=i, x-y<=j} a[x][y-x]
// 即沿 主对角线 (i-j=k) 方向的二维前缀和
// 转换: (i, j) → (i, i-j + offset) (主对角线) 或 (i, i+j) (副对角线)

// 菱形区域和 (Manhattan 距离 ≤ R 的区域)
// 方法: 将矩阵旋转 45°, 菱形变为矩形 → 用普通 2D 前缀和
// 旋转: (i, j) → (i+j, i-j+n)
// 曼哈顿距离 ≤ R 在原空间是菱形, 在旋转空间是矩形
struct DiamondSum {
  int n, m;
  vector<vector<i64>> pre; // 旋转后的前缀和, 大小 (n+m+2)×(n+m+2)
  DiamondSum(const vector<vector<i64>> &a) : n(a.size()), m(a[0].size()) {
    pre.assign(n + m + 2, vector<i64>(n + m + 2));
    for (int i = 0; i < n; i++)
      for (int j = 0; j < m; j++)
        pre[i + j + 1][i - j + n] = a[i][j];
    for (int i = 1; i < (int)pre.size(); i++)
      for (int j = 1; j < (int)pre[0].size(); j++)
        pre[i][j] += pre[i-1][j] + pre[i][j-1] - pre[i-1][j-1];
  }
  // 查询以 (i,j) 为中心, 曼哈顿半径 ≤ R 的菱形区域和
  i64 query(int i, int j, int R) {
    int x = i + j + 1, y = i - j + n;
    int x1 = max(1, x - R), x2 = min((int)pre.size() - 1, x + R);
    int y1 = max(1, y - R), y2 = min((int)pre[0].size() - 1, y + R);
    return pre[x2][y2] - pre[x1-1][y2] - pre[x2][y1-1] + pre[x1-1][y1-1];
  }
};
