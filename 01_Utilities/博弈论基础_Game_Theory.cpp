// 博弈论基础 (Game Theory)
// 有向图游戏 SG 函数, Nim 游戏判定, 阶梯 Nim, 反 Nim (Misère Nim)
// Category: 03_Math / Misc

namespace GameTheory {
  // SG 函数: mex of {sg[v] for v in to[u]}
  // 单个游戏的 SG 值: sg[u]
  vector<int> get_sg(const vector<vector<int>> &g) {
    int n = g.size();
    vector<int> sg(n, -1);
    function<void(int)> dfs = [&](int u) {
      if (sg[u] != -1) return;
      vector<int> nxt;
      for (int v : g[u]) { dfs(v); nxt.push_back(sg[v]); }
      sort(nxt.begin(), nxt.end());
      nxt.erase(unique(nxt.begin(), nxt.end()), nxt.end());
      sg[u] = 0;
      while (sg[u] < (int)nxt.size() && nxt[sg[u]] == sg[u]) sg[u]++;
    };
    for (int i = 0; i < n; i++) if (sg[i] == -1) dfs(i);
    return sg;
  }

  // Nim: 先手必胜 iff xor(a_i) != 0
  bool nim(const vector<int> &a) {
    int x = 0;
    for (int v : a) x ^= v;
    return x != 0;
  }

  // 阶梯 Nim: 奇数台阶石子 xor
  bool stair_nim(const vector<int> &a) {
    int x = 0;
    for (int i = 0; i < (int)a.size(); i += 2) x ^= a[i];
    return x != 0;
  }

  // Anti-Nim (Misère Nim): 先手必胜 iff
  //   (全部堆 <= 1 且 xor=0) 或 (存在堆 > 1 且 xor!=0)
  bool misere_nim(const vector<int> &a) {
    int x = 0, mx = 0;
    for (int v : a) x ^= v, mx = max(mx, v);
    if (mx <= 1) return x == 0;
    return x != 0;
  }

  // Bash 博弈: 每次取 1..m 个, 先手必胜 iff n % (m+1) != 0
  bool bash(int n, int m) { return n % (m + 1) != 0; }

  // Wythoff 博弈: 两堆石子, 每次从一堆取任意个或同时从两堆取相同个
  // 先手必败 iff a = floor(k*phi), b = a + k (phi = (1+sqrt(5))/2)
  bool wythoff(int a, int b) {
    if (a > b) swap(a, b);
    double phi = (1. + sqrt(5.)) / 2.;
    int k = b - a;
    return a != (int)(k * phi);
  }
}
