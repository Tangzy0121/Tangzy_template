// 珂朵莉树 (ODT)
// 区间约定: [l, r) 左闭右开
// Category: 数据结构 (Data Structures)

struct ODT {
  using i64 = long long;
  map<int, i64> M;
  // 分裂成[1, p)[p, +inf)，返回后者迭代器
  auto split(int p) {
    auto it = prev(M.upper_bound(p));
    return M.insert(it, make_pair(p, it->second));
  }
  // 区间赋值 [l, r)
  void assign(int l, int r, int v) {
    auto it = split(l);
    auto end = split(r);
    M.erase(it, end);
    M[l] = v;
  }
  // 执行操作 [l, r)
  // void perform(int l, int r) {
    //   auto it = split(l);
    //   auto end = split(r);
    //   while (it != end) {
      //     // DO something...
      //     it = next(it);
    //   }
  // }
};
