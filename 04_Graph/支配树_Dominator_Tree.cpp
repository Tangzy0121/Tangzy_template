// 支配树 (Dominator Tree)
// Category: 图论 (Graph Theory)

struct DominatorTree {
  int n, timer;
  vector<vector<int>> g, rg, bucket, domTree;
  vector<int> sdom, par, dsu, label, arr, rev, idom;

  DominatorTree(int n) : n(n), g(n), rg(n), bucket(n), domTree(n),
    sdom(n), par(n), dsu(n), label(n), arr(n, -1), rev(n, -1), idom(n, -1), timer(0) {
    iota(dsu.begin(), dsu.end(), 0);
    iota(label.begin(), label.end(), 0);
  }

  void addEdge(int u, int v) { g[u].push_back(v); }

  void dfs(int v) {
    arr[v] = timer; rev[timer] = v;
    sdom[timer] = dsu[timer] = label[timer] = timer;
    timer++;
    for (int to : g[v]) {
      if (arr[to] == -1) {
        dfs(to);
        par[arr[to]] = arr[v];
      }
      rg[arr[to]].push_back(arr[v]);
    }
  }

  int find(int v, int x = 0) {
    if (v == dsu[v]) return x ? -1 : v;
    int p = find(dsu[v], x + 1);
    if (p == -1) return x ? dsu[v] : label[v];
    if (sdom[label[dsu[v]]] < sdom[label[v]]) label[v] = label[dsu[v]];
    dsu[v] = p;
    return x ? p : label[v];
  }

  void build(int root) {
    dfs(root);
    for (int i = timer - 1; i >= 0; i--) {
      for (int w : rg[i]) {
        int t = find(w);
        sdom[i] = min(sdom[i], sdom[t]);
      }
      if (i) bucket[sdom[i]].push_back(i);
      for (int w : bucket[i]) {
        int t = find(w);
        if (sdom[t] == sdom[w]) idom[w] = sdom[w];
        else idom[w] = t;
      }
      if (i) dsu[i] = par[i];
    }
    for (int i = 1; i < timer; i++) {
      if (idom[i] != sdom[i]) idom[i] = idom[idom[i]];
      domTree[rev[idom[i]]].push_back(rev[i]);
    }
  }
};
