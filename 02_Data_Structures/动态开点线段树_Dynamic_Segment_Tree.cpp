// 动态开点线段树 (Dynamic Segment Tree)
// 区间约定: [l, r) 左闭右开
// Category: 数据结构 (Data Structures)

template<typename Info, bool WithLazy = false, typename Tag = int>
struct DynamicSegTree {
  int n, root = 0, sz = 0;
  vector<Info> infos; vector<Tag> tags; vector<int> left, right;
  DynamicSegTree(int n_, int q) : n(n_) {
    int m = min(512 * 1024 * 1024 / (int)(sizeof(Info) + sizeof(Tag) + 8), q * __lg(n_) * 4);
    infos.resize(m + 1); if constexpr (WithLazy) tags.resize(m + 1);
    left.resize(m + 1); right.resize(m + 1);
  }
  void apply(int p, const Tag &t) {
    infos[p].apply(t);
    if constexpr (WithLazy) tags[p] = tags[p] + t;
  }
  void push_down(int p) {
    apply(left[p], tags[p]);
    apply(right[p], tags[p]);
    tags[p] = Tag();
  }
  void push_up(int p) { infos[p] = infos[left[p]] + infos[right[p]]; }
  void new_node(int &p) {
    if (!p) { p = ++sz;
    infos[p] = Info();
    };
  }
  void insert(int &p, int l, int r, int x, const Info &v) {
    new_node(p); if (r - l == 1) {
      infos[p] = v;
      return;
    }
    int mid = (l + r) >> 1; if constexpr (WithLazy) push_down(p);
    if (x < mid) insert(left[p], l, mid, x, v);
    else insert(right[p], mid, r, x, v);
    push_up(p);
  }
  void update(int &p, int l, int r, int L, int R, const Tag &t) {
    new_node(p); if (L <= l && r <= R) {
      apply(p, t);
      return;
    }
    int mid = (l + r) >> 1; if constexpr (WithLazy) push_down(p);
    if (L < mid) update(left[p], l, mid, L, R, t);
    if (R > mid) update(right[p], mid, r, L, R, t);
    push_up(p);
  }
  Info query(int &p, int l, int r, int L, int R) {
    new_node(p); if (L <= l && r <= R) return infos[p];
    int mid = (l + r) >> 1; if constexpr (WithLazy) push_down(p);
    if (R <= mid) return query(left[p], l, mid, L, R);
    if (L >= mid) return query(right[p], mid, r, L, R);
    return query(left[p], l, mid, L, R) + query(right[p], mid, r, L, R);
  }
  void insert(int x, const Info &v) { insert(root, 0, n, x, v); }
  void update(int l, int r, const Tag &t) { update(root, 0, n, l, r, t); }
  Info query(int l, int r) { return query(root, 0, n, l, r); }
};
