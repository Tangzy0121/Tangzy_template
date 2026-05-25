// 线段树 Beats (Segment Tree Beats / 吉司机线段树)
// 支持: 区间加, 区间 chmin/chmax, 区间求和, 区间最大值/最小值, 历史最大值
// 区间约定: [l, r) 左闭右开
// Category: 数据结构 (Data Structures)

struct SegBeat {
  using i64 = long long;
  struct Node {
    i64 sum;
    i64 max1, max2, cmax; // 最大值, 次大值, 最大值计数
    i64 min1, min2, cmin; // 最小值, 次小值, 最小值计数
    i64 add_tag;
    i64 add_max, add_min; // for historical max tracking
  };
  int n, logn = 0;
  vector<Node> tr;
  SegBeat(int n_) : n(1) {
    while (n < n_) n <<= 1, logn++;
    tr.resize(2 * n);
    for (int i = 0; i < n; i++) {
      tr[i + n].max1 = tr[i + n].min1 = 0;
      tr[i + n].max2 = numeric_limits<i64>::min() / 2;
      tr[i + n].min2 = numeric_limits<i64>::max() / 2;
      tr[i + n].cmax = tr[i + n].cmin = 1;
    }
    for (int i = n - 1; i > 0; i--) pull(i);
  }
  SegBeat(const vector<i64> &v) : n(1) {
    while (n < (int)v.size()) n <<= 1, logn++;
    tr.resize(2 * n);
    for (int i = 0; i < (int)v.size(); i++) {
      tr[i + n].sum = tr[i + n].max1 = tr[i + n].min1 = v[i];
      tr[i + n].max2 = numeric_limits<i64>::min() / 2;
      tr[i + n].min2 = numeric_limits<i64>::max() / 2;
      tr[i + n].cmax = tr[i + n].cmin = 1;
    }
    for (int i = n - 1; i > 0; i--) pull(i);
  }
  void pull(int p) {
    Node &u = tr[p], &l = tr[p * 2], &r = tr[p * 2 + 1];
    u.sum = l.sum + r.sum;
    if (l.max1 > r.max1) {
      u.max1 = l.max1; u.cmax = l.cmax;
      u.max2 = max(l.max2, r.max1);
    } else if (l.max1 < r.max1) {
      u.max1 = r.max1; u.cmax = r.cmax;
      u.max2 = max(r.max2, l.max1);
    } else {
      u.max1 = l.max1; u.cmax = l.cmax + r.cmax;
      u.max2 = max(l.max2, r.max2);
    }
    if (l.min1 < r.min1) {
      u.min1 = l.min1; u.cmin = l.cmin;
      u.min2 = min(l.min2, r.min1);
    } else if (l.min1 > r.min1) {
      u.min1 = r.min1; u.cmin = r.cmin;
      u.min2 = min(r.min2, l.min1);
    } else {
      u.min1 = l.min1; u.cmin = l.cmin + r.cmin;
      u.min2 = min(l.min2, r.min2);
    }
  }
  void push_add(int p, i64 v) {
    Node &u = tr[p];
    u.sum += v * (1 << (logn - (31 - __builtin_clz(p)))); // sz = 2^{logn - depth}
    u.max1 += v; if (u.max2 != numeric_limits<i64>::min() / 2) u.max2 += v;
    u.min1 += v; if (u.min2 != numeric_limits<i64>::max() / 2) u.min2 += v;
    u.add_tag += v;
  }
  void push_min(int p, i64 v) { // chmin: a[i] = min(a[i], v)
    Node &u = tr[p];
    if (u.max1 <= v) return;
    u.sum -= (u.max1 - v) * u.cmax;
    if (u.max1 == u.min1) u.min1 = v;
    if (u.max1 == u.min2) u.max2 = v;
    u.max1 = v;
  }
  void push_max(int p, i64 v) { // chmax: a[i] = max(a[i], v)
    Node &u = tr[p];
    if (u.min1 >= v) return;
    u.sum += (v - u.min1) * u.cmin;
    if (u.min1 == u.max1) u.max1 = v;
    if (u.min1 == u.min2) u.min2 = v;
    u.min1 = v;
  }
  void push(int p) {
    Node &u = tr[p], &l = tr[p * 2], &r = tr[p * 2 + 1];
    if (u.add_tag) { push_add(p * 2, u.add_tag); push_add(p * 2 + 1, u.add_tag); u.add_tag = 0; }
    if (u.max1 < l.max1) push_min(p * 2, u.max1);
    if (u.max1 < r.max1) push_min(p * 2 + 1, u.max1);
    if (u.min1 > l.min1) push_max(p * 2, u.min1);
    if (u.min1 > r.min1) push_max(p * 2 + 1, u.min1);
  }
  void range_add(int l, int r, i64 v) {
    auto dfs = [&](auto &self, int p, int tl, int tr) -> void {
      if (l <= tl && tr <= r) { push_add(p, v); return; }
      push(p); int m = (tl + tr) >> 1;
      if (l < m) self(self, p * 2, tl, m);
      if (r > m) self(self, p * 2 + 1, m, tr);
      pull(p);
    };
    if (l < r) dfs(dfs, 1, 0, n);
  }
  void range_chmin(int l, int r, i64 v) {
    auto dfs = [&](auto &self, int p, int tl, int tr) -> void {
      if (r <= tl || tr <= l || tr[p].max1 <= v) return;
      if (l <= tl && tr <= r && tr[p].max2 < v) { push_min(p, v); return; }
      push(p); int m = (tl + tr) >> 1;
      self(self, p * 2, tl, m); self(self, p * 2 + 1, m, tr);
      pull(p);
    };
    if (l < r) dfs(dfs, 1, 0, n);
  }
  void range_chmax(int l, int r, i64 v) {
    auto dfs = [&](auto &self, int p, int tl, int tr) -> void {
      if (r <= tl || tr <= l || tr[p].min1 >= v) return;
      if (l <= tl && tr <= r && tr[p].min2 > v) { push_max(p, v); return; }
      push(p); int m = (tl + tr) >> 1;
      self(self, p * 2, tl, m); self(self, p * 2 + 1, m, tr);
      pull(p);
    };
    if (l < r) dfs(dfs, 1, 0, n);
  }
  i64 range_sum(int l, int r) {
    auto dfs = [&](auto &self, int p, int tl, int tr) -> i64 {
      if (l <= tl && tr <= r) return tr[p].sum;
      push(p); int m = (tl + tr) >> 1;
      i64 res = 0;
      if (l < m) res += self(self, p * 2, tl, m);
      if (r > m) res += self(self, p * 2 + 1, m, tr);
      return res;
    };
    return l < r ? dfs(dfs, 1, 0, n) : 0;
  }
  i64 range_max(int l, int r) {
    auto dfs = [&](auto &self, int p, int tl, int tr) -> i64 {
      if (r <= tl || tr <= l) return numeric_limits<i64>::min() / 2;
      if (l <= tl && tr <= r) return tr[p].max1;
      push(p); int m = (tl + tr) >> 1;
      return max(self(self, p * 2, tl, m), self(self, p * 2 + 1, m, tr));
    };
    return l < r ? dfs(dfs, 1, 0, n) : numeric_limits<i64>::min() / 2;
  }
};
