// 线段树套 ST 表 (2D Static RMQ with Row Updates)
// 线段树叶节点 = 一行 (ST表), 支持单行更新, 矩形查询 O(log n) 个 ST 表
// 适用: 矩阵单行修改 + 矩形最值查询
// Category: 数据结构 (Data Structures)

#include "ST_表_Sparse_Table.cpp"

struct SegTreeOfSparseTable {
  vector<vector<int>> a;           // 原始矩阵
  vector<SparseTable<int, function<int(int,int)>>> seg;
  int n, m;

  SegTreeOfSparseTable(const vector<vector<int>> &mat)
    : a(mat), n(mat.size()), m(mat[0].size()) {
    seg.resize(4 * n, SparseTable<int, function<int(int,int)>>(
      vector<int>(), [](int x, int y) { return max(x, y); }));
    build(1, 0, n);
  }
  void build(int p, int l, int r) {
    if (r - l == 1) { seg[p] = SparseTable<int, function<int(int,int)>>>(a[l],
      [](int x, int y) { return max(x, y); }); return; }
    int mid = (l + r) >> 1;
    build(p * 2, l, mid); build(p * 2 + 1, mid, r);
    pull(p, 0, m); // 逐列 merge
  }
  void pull(int p, int c1, int c2) {
    // 线段树节点合并: 对每列取 max
    vector<int> merged(m);
    auto &l = seg[p * 2], &r = seg[p * 2 + 1];
    for (int j = 0; j < m; j++) merged[j] = max(l.query(j, j + 1), r.query(j, j + 1));
    seg[p] = SparseTable<int, function<int(int,int)>>>(merged,
      [](int x, int y) { return max(x, y); });
  }
  void update_row(int p, int l, int r, int row, const vector<int> &new_row) {
    if (r - l == 1) { seg[p] = SparseTable<int, function<int(int,int)>>>(new_row,
      [](int x, int y) { return max(x, y); }); return; }
    int mid = (l + r) >> 1;
    if (row < mid) update_row(p * 2, l, mid, row, new_row);
    else update_row(p * 2 + 1, mid, r, row, new_row);
    pull(p, 0, m);
  }
  int query_rect(int p, int l, int r, int r1, int r2, int c1, int c2) {
    if (r1 <= l && r <= r2) return seg[p].query(c1, c2);
    int mid = (l + r) >> 1, res = 0;
    if (r1 < mid) res = max(res, query_rect(p * 2, l, mid, r1, r2, c1, c2));
    if (r2 > mid) res = max(res, query_rect(p * 2 + 1, mid, r, r1, r2, c1, c2));
    return res;
  }
};
