// 带修莫队 (Mo's Algorithm with Updates)
// 例题: 洛谷 P1903 数颜色 / 带修 HH 项链
// 序列 a[0..n-1], q 次操作: 询问区间不同数个数, 或单点修改
// 块大小: n^{2/3}, O(n^{5/3})
// Category: 数据结构 (Data Structures)

struct MoWithUpdate {
  int n, m, block, qid = 0, uid = 0;
  struct Query { int l, r, t, id; }; // t: 在这个询问之前有几次修改
  struct Update { int pos, old, nw; };
  vector<Query> qs;
  vector<Update> us;

  MoWithUpdate(int n_, int m_) : n(n_), m(m_) {
    block = pow(n, 2.0 / 3);
    qs.reserve(m); us.reserve(m);
  }
  void add_query(int l, int r) { qs.push_back({l, r, uid, qid++}); }
  void add_update(int pos, int val) { us.push_back({pos, -1, val}); uid++; }
  // us 需要在实际调用 solve 前填充 old 值

  vector<int> solve(vector<int> &a) {
    sort(qs.begin(), qs.end(), [&](auto &x, auto &y) {
      int bx = x.l / block, by = y.l / block;
      if (bx != by) return bx < by;
      int rx = x.r / block, ry = y.r / block;
      if (rx != ry) return (bx & 1) ? rx > ry : rx < ry;
      return x.t < y.t;
    });
    vector<int> ans(qid), cnt(1000001); // cnt 大小根据值域调整
    int l = 0, r = -1, t = 0, cur = 0;
    auto add = [&](int x) { if (++cnt[x] == 1) cur++; };
    auto remove = [&](int x) { if (--cnt[x] == 0) cur--; };
    auto apply = [&](int t, int l, int r) {
      auto [pos, old, nw] = us[t];
      if (l <= pos && pos <= r) { remove(old); add(nw); }
      a[pos] = nw;
    };
    auto undo = [&](int t, int l, int r) {
      auto [pos, old, nw] = us[t];
      if (l <= pos && pos <= r) { remove(nw); add(old); }
      a[pos] = old;
    };
    for (auto [ql, qr, qt, id] : qs) {
      while (t < qt) apply(t++, l, r);
      while (t > qt) undo(--t, l, r);
      while (l > ql) add(a[--l]);
      while (r < qr) add(a[++r]);
      while (l < ql) remove(a[l++]);
      while (r > qr) remove(a[r--]);
      ans[id] = cur;
    }
    return ans;
  }
};
