// 线段树分治 (Segment Tree Divide & Conquer)
// Category: 数据结构 (Data Structures)

template<class Event>
struct SegTreeDivConq {
  int n;
  vector<vector<Event>> tree;
  SegTreeDivConq(int q) : n(q), tree(4 << __lg(q)) {}
  void add(int l, int r, const Event &e) {
    auto dfs = [&](auto &self, int p, int tl, int tr) -> void {
      if (l <= tl && tr <= r) { tree[p].push_back(e); return; }
      int m = (tl + tr) >> 1;
      if (l <= m) self(self, p * 2, tl, m);
      if (r > m) self(self, p * 2 + 1, m + 1, tr);
    };
    if (l < r) dfs(dfs, 1, 0, n - 1);
  }
  template<class Apply, class Rollback, class Answer>
  void solve(Apply apply, Rollback rollback, Answer answer,
             int p = 1, int l = 0, int r = -1) {
    if (r == -1) r = n - 1;
    int tm = rollback(); // 记录回滚点
    for (auto &e : tree[p]) apply(e);
    if (l == r) answer(l);
    else { int m = (l + r) >> 1; solve(apply, rollback, answer, p*2, l, m);
           solve(apply, rollback, answer, p*2+1, m+1, r); }
    rollback(); // 回滚
    (void)tm;   // rollback 内部自己记录状态栈
  }
};
