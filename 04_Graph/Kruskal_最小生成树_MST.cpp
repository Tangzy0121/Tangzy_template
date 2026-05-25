// Kruskal 最小生成树 (MST)
// Category: 图论 (Graph Theory)

template<typename T>
pair<T, vector<tuple<int, int, T>>> kruskal(int n, vector<tuple<T, int, int>> &edges) {
  sort(edges.begin(), edges.end()); DSU dsu(n + 1);
  T total = 0; vector<tuple<int, int, T>> tree;
  for (auto [w, u, v] : edges) {
    if (dsu.merge(u, v)) {
      total += w;
      tree.emplace_back(u, v, w);
    }
  }
  return {total, tree};
}
