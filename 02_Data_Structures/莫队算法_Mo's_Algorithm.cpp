// 莫队算法 (Mo's Algorithm)
// Category: 数据结构 (Data Structures)

struct Mo {
  int n, block;
  struct Query { int l, r, idx; };
  vector<Query> qs;
  Mo(int n_, const vector<pair<int, int>> &queries) : n(n_), block(sqrt(n) + 1) {
    for (int i = 0; i < (int)queries.size(); i++)
    qs.push_back({queries[i].first, queries[i].second, i});
  }
  template<typename Add, typename Remove, typename Answer>
  vector<decltype(declval<Answer>()())> solve(Add &add, Remove &remove, Answer &get) {
    sort(qs.begin(), qs.end(), [&](const Query &a, const Query &b) {
      int ba = a.l / block, bb = b.l / block;
      if (ba != bb) return ba < bb;
      return (ba & 1) ? a.r > b.r : a.r < b.r;
    });
    vector<decltype(get())> ans(qs.size());
    int l = 0, r = -1;
    for (auto [ql, qr, idx] : qs) {
      while (l > ql) add(--l);
      while (r < qr) add(++r);
      while (l < ql) remove(l++);
      while (r > qr) remove(r--);
      ans[idx] = get();
    }
    return ans;
  }
};
