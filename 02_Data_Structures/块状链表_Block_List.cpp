// 块状链表 (Block List)
// 支持: 插入, 删除, 区间查询, 第k个元素, 按值查询rank
// Category: 数据结构 (Data Structures)

template<typename T>
struct BlockList {
  static const int B = 700;
  struct Block {
    vector<T> a;
    Block() { a.reserve(B * 2); }
    int size() { return a.size(); }
  };
  list<Block> blocks;
  BlockList() {}
  BlockList(const vector<T> &v) {
    blocks.emplace_back();
    for (T x : v) { blocks.back().a.push_back(x); }
    if (blocks.back().size() > B) split(prev(blocks.end()));
  }
  void split(typename list<Block>::iterator it) {
    if (it->size() <= B * 2) return; // 不需要分裂
    int mid = it->size() / 2;
    Block nb;
    nb.a.assign(it->a.begin() + mid, it->a.end());
    it->a.resize(mid);
    blocks.insert(next(it), move(nb));
  }
  typename list<Block>::iterator find_kth(int &k) {
    for (auto it = blocks.begin(); it != blocks.end(); it++) {
      if (k < it->size()) return it;
      k -= it->size();
    }
    return blocks.end();
  }
  void insert(int pos, T x) {
    int k = pos;
    auto it = find_kth(k);
    if (it == blocks.end()) { blocks.emplace_back(); it = prev(blocks.end()); }
    it->a.insert(it->a.begin() + k, x);
    split(it);
  }
  void erase(int pos) {
    int k = pos;
    auto it = find_kth(k);
    if (it == blocks.end()) return;
    it->a.erase(it->a.begin() + k);
    if (it->a.empty()) blocks.erase(it);
  }
  T kth(int k) {
    auto it = find_kth(k);
    return it->a[k];
  }
  int rank(T x) {
    int cnt = 0;
    for (auto &b : blocks) {
      cnt += lower_bound(b.a.begin(), b.a.end(), x) - b.a.begin();
    }
    return cnt;
  }
  // 区间查询 [l, r)
  template<typename F>
  void range_query(int l, int r, F f) {
    int kl = l, kr = r;
    auto lit = find_kth(kl), rit = find_kth(kr);
    if (lit == rit) {
      for (int i = kl; i < kr; i++) f(lit->a[i]);
      return;
    }
    for (int i = kl; i < lit->size(); i++) f(lit->a[i]);
    for (auto it = next(lit); it != rit; it++)
      for (T &x : it->a) f(x);
    for (int i = 0; i < kr; i++) f(rit->a[i]);
  }
};
