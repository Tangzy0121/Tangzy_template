// 并查集 (DSU) - 带权并查集
// Category: 数据结构 (Data Structures)

struct DSU {
  vector<int> f, siz;
  vector<int> weight;

  DSU() {}
  DSU(int n) { init(n); }

  void init(int n) {
    f.resize(n);
    iota(f.begin(), f.end(), 0);
    siz.assign(n, 1);
    weight.assign(n, 0);
  }

  int find(int x) {
    if (f[x] == x) {
      return x;
    }
    int anc = find(f[x]);
    // 这里要改成题目需要的运算
    weight[x] += weight[f[x]];
    return f[x] = anc;
  }

  bool same(int x, int y) { return find(x) == find(y); }

  bool merge(int x, int y, int w) {
    int from = find(x);
    int to = find(y);
    if (from == to) {
      // 这里要改成题目需要的运算
      return (weight[x] - weight[y]) == w;
    }
    siz[to] += siz[from];
    f[from] = to;
    // 这里要改成题目需要的运算
    weight[from] = weight[y] - weight[x] + w;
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
