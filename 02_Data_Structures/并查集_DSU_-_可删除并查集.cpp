// 并查集 (DSU) - 可删除并查集
// Category: 数据结构 (Data Structures)

struct DSU {
  vector<int> f, siz;
  vector<int> idx;

  DSU() {}
  DSU(int n) { init(n); }

  void init(int n) {
    f.resize(n);
    iota(f.begin(), f.end(), 0);
    siz.assign(n, 1);
    idx.resize(n);
    iota(idx.begin(), idx.end(), 0);
  }

  int remove(int x) {
    int from = find(x);
    idx[x] = f.size();
    f.push_back(f.size());
    siz.push_back(1);
    return from;
  }

  int find_by_idx(int x) {
    if (f[x] == x) {
      return x;
    }
    return f[x] = find_by_idx(f[x]);
  }

  int find(int x) {
    return find_by_idx(idx[x]);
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
    erase_if(res, [](const vector<int> &v) {
      return v.empty();
    });
    return res;
  }
};
