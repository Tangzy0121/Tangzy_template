// 点分治 — 树上距离 ≤ k 的点对计数
// 例题: 洛谷 P4178 Tree
// n 个节点的树, 每条边有权, 求距离 ≤ k 的点对 (u,v) 数量 (u≠v)
// O(n log^2 n)
// Category: 图论 (Graph Theory)

using i64 = long long;
// 使用 Fenwick / 排序双指针 统计
i64 count_paths_le_k(vector<int> &paths, int k) {
  sort(paths.begin(), paths.end());
  i64 res = 0;
  for (int l = 0, r = (int)paths.size() - 1; l < r; l++) {
    while (l < r && paths[l] + paths[r] > k) r--;
    res += r - l;
  }
  return res;
}

i64 solve_centroid(const vector<vector<pair<int, int>>> &g, int n, int k) {
  vector<int> sz(n + 1), vis(n + 1);
  i64 ans = 0;

  auto get_sz = [&](auto &self, int u, int fa) -> int {
    sz[u] = 1;
    for (auto [v, w] : g[u]) if (v != fa && !vis[v]) sz[u] += self(self, v, u);
    return sz[u];
  };
  auto get_cent = [&](auto &self, int u, int fa, int total) -> int {
    for (auto [v, w] : g[u])
      if (v != fa && !vis[v] && sz[v] * 2 > total)
        return self(self, v, u, total);
    return u;
  };
  auto calc = [&](auto &self, int u, int fa, int dep, vector<int> &paths) -> void {
    paths.push_back(dep);
    for (auto [v, w] : g[u]) if (v != fa && !vis[v])
      self(self, v, u, dep + w, paths);
  };

  auto solve = [&](auto &self, int u) -> void {
    int cent = get_cent(get_cent, u, 0, get_sz(get_sz, u, 0));
    vis[cent] = 1;
    vector<int> global = {0}; // 重心自己
    for (auto [v, w] : g[cent]) if (!vis[v]) {
      vector<int> paths;
      calc(calc, v, cent, w, paths);
      // 统计: (经过重心的路径) + (一端在重心的路径)
      ans += count_paths_le_k(paths, k); // 一端在重心: 单独计数
      // 减去子树内部 (容斥)
      for (auto &d : paths) if (d <= k) ans++;
      // 与之前子树的组合
      for (auto d : paths)
        ans += upper_bound(global.begin(), global.end(), k - d) - global.begin();
      // 将当前子树加入全局
      global.insert(global.end(), paths.begin(), paths.end());
      sort(global.begin(), global.end());
    }
    for (auto [v, w] : g[cent]) if (!vis[v]) self(self, v);
  };
  solve(solve, 1);
  return ans;
}
