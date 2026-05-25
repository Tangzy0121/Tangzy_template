// 二次离线莫队 — 区间逆序对
// 例题: 洛谷 P5047 Yuno loves sqrt technology II
// 给定序列 a[0..n-1], q 次询问 [l, r) 的逆序对个数
// 莫队移动时, add/remove 不能 O(1) 做, 但可以前缀差分 → 二次离线
// O(n sqrt(n))
// 依赖 Fenwick
// Category: 数据结构 (Data Structures)

#include "树状数组_Fenwick_Tree_BIT_-_基础树状数组_1D.cpp"
using i64 = long long;

struct MoTwice {
  int n, block;
  struct Query { int l, r, id; };
  // 二次离线: pre[i] = {(l, r, sign, id)} 表示要查询 [l, r] 对 id 的贡献 * sign
  vector<vector<tuple<int, int, int, int>>> pre, suf;

  template<typename T>
  MoTwice(int n_, const vector<pair<int, int>> &queries, const vector<T> &a)
      : n(n_), block(sqrt(n) + 1) {
    int m = queries.size();
    vector<Query> qs(m);
    for (int i = 0; i < m; i++)
      qs[i] = {queries[i].first, queries[i].second, i};

    sort(qs.begin(), qs.end(), [&](auto &p, auto &q) {
      if (p.l / block != q.l / block) return p.l / block < q.l / block;
      return (p.l / block & 1) ? p.r > q.r : p.r < q.r;
    });

    pre.resize(n + 1); suf.resize(n + 1);
    int l = 1, r = 0;
    for (auto [ql, qr, id] : qs) {
      if (l > ql) pre[r + 1].emplace_back(ql, l - 1, 1, id);
      while (l > ql) l--;
      if (r < qr - 1) suf[l].emplace_back(r + 1, qr - 1, 1, id);
      while (r < qr - 1) r++;
      if (l < ql) pre[r + 1].emplace_back(l, ql - 1, -1, id);
      while (l < ql) l++;
      if (r > qr - 1) suf[l].emplace_back(qr, r, -1, id);
      while (r > qr - 1) r--;
    }
  }

  // 扫描 left → right, 维护 Fenwick 求逆序对贡献
  // [l, r] 对 idx 的贡献 = sum_{i=l}^{r} f(i, idx)
  // 其中 f(i, idx) = [0, i] 中 > a[idx] 的元素个数 (或 < 取决于方向)
  // 两次扫描: 一次左→右求前缀逆序对, 一次右→左求后缀逆序对
  // 具体实现需配合序列值 a[]
};
