// 二维单调队列 — 二维滑动窗口最小值/最大值
// n*m 矩阵, kx*ky 的窗口, 求每个窗口的最值
// O(n*m): 先对每行做 1D 单调队列, 再对列做
// Category: 数据结构 (Data Structures)

vector<vector<int>> sliding_min_2d(const vector<vector<int>> &a, int kx, int ky) {
  int n = a.size(), m = a[0].size();
  // 每行水平滑动
  vector row_min(n, vector<int>(m - ky + 1));
  for (int i = 0; i < n; i++) {
    deque<int> q; // 存下标
    for (int j = 0; j < m; j++) {
      while (!q.empty() && a[i][q.back()] >= a[i][j]) q.pop_back();
      q.push_back(j);
      while (q.front() <= j - ky) q.pop_front();
      if (j >= ky - 1) row_min[i][j - ky + 1] = a[i][q.front()];
    }
  }
  // 每列垂直滑动
  int h = n - kx + 1, w = m - ky + 1;
  vector res(h, vector<int>(w));
  for (int j = 0; j < w; j++) {
    deque<int> q;
    for (int i = 0; i < n; i++) {
      while (!q.empty() && row_min[q.back()][j] >= row_min[i][j]) q.pop_back();
      q.push_back(i);
      while (q.front() <= i - kx) q.pop_front();
      if (i >= kx - 1) res[i - kx + 1][j] = row_min[q.front()][j];
    }
  }
  return res;
}
// 最大值: 把 >= 改为 <= 即可
