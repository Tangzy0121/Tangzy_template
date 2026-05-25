// 并查集 (DSU) - 普通并查集
// Category: 数据结构 (Data Structures)

struct DSU {
  vector<int> f, siz;

  DSU() {}
  DSU(int n) { init(n); }

  void init(int n) {
    f.resize(n);
    iota(f.begin(), f.end(), 0);
    siz.assign(n, 1);
  }

  int find(int x) {
    while (x != f[x]) {
      x = f[x] = f[f[x]];
    }
    return x;
  }

  bool same(int x, int y) { return find(x) == find(y); }

  bool merge(int x, int y) {
    int from = find(x);
    int to = find(y);
    if (from == to) {
      return false;
    }
    siz[to] += siz[from];
    f[from] = to;
    return true;
  }

  int size(int x) { return siz[find(x)]; }

  vector<vector<int>> groups(int begin = 0, int end = -1) {
    if (end == -1) {
      end = f.size();
    }
    vector<vector<int>> res(f.size());
    for (int i = begin; i < end; i++) {
      res[find(i)].push_back(i);
    }
    res.erase(remove_if(res.begin(), res.end(),
    [](const vector<int>& v) { return v.empty(); }),
    res.end());
    return res;
  }
};
