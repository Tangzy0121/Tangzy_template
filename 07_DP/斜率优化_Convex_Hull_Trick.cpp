// 斜率优化 DP (Convex Hull Trick)
// 优化形如 dp[i] = min_{j<i} { dp[j] + a[i] * b[j] + c[j] } + d[i]
// Category: 07_DP

using i64 = long long;
struct Line {
  i64 k, b;
  i64 eval(i64 x) const { return k * x + b; }
  // 交点: (b2 - b1) / (k1 - k2), 为了避免浮点用交叉乘
  // floor(x) where Line this surpasses Line o
  i64 intersect(const Line &o) const {
    return (o.b - b) / (k - o.k); // k 递减时
  }
};

// 凸壳 (维护下凸壳, 查询最小值)
// 若斜率 k 单调递减 + 查询 x 单调递增 → 可用双端队列 O(n)
// 若斜率不单调 → 二分查找
// 若查询 x 不单调 → 李超线段树
struct CHT {
  deque<Line> q;
  // 插入: k 需单调递减 (维护下凸壳)
  void add(i64 k, i64 b) {
    while (q.size() >= 2) {
      Line l1 = q[q.size() - 2], l2 = q.back();
      if ((b - l2.b) * (l1.k - l2.k) >= (l2.b - l1.b) * (l2.k - k)) q.pop_back();
      else break;
    }
    q.push_back({k, b});
  }
  // 查询: x 需单调递增
  i64 query(i64 x) {
    while (q.size() >= 2 && q[0].eval(x) >= q[1].eval(x)) q.pop_front();
    return q[0].eval(x);
  }
  // 查询: x 不单调, 三分/二分
  i64 query_bsearch(i64 x) {
    int l = 0, r = q.size() - 1;
    while (l < r) {
      int m = (l + r) >> 1;
      if (q[m].eval(x) < q[m + 1].eval(x)) r = m;
      else l = m + 1;
    }
    return q[l].eval(x);
  }
};

// 另一种常见形式: dp[i] = min_{j<i} { (dp[j] + ...) + (X_i - X_j)^2 }
// 可利用完全平方展开转化为 Convex Hull Trick
