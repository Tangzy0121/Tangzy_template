// 最大团 (Bron-Kerbosch)
// Category: 图论 (Graph Theory)

struct MaxClique {
  int n;
  vector<vector<int>> g;
  vector<int> best;

  MaxClique(int n) : n(n), g(n) {}

  void addEdge(int u, int v) {
    g[u].push_back(v); g[v].push_back(u);
  }

  void bk(vector<int>& R, vector<int>& P, vector<int>& X) {
    if (P.empty() && X.empty()) {
      if (R.size() > best.size()) best = R;
      return;
    }
    if (R.size() + P.size() <= best.size()) return;

    vector<int> uni = P;
    uni.insert(uni.end(), X.begin(), X.end());
    int u = uni[0], maxDeg = 0;
    for (int v : uni) {
      int deg = 0;
      for (int w : P) if (find(g[v].begin(), g[v].end(), w) != g[v].end()) deg++;
      if (deg > maxDeg) { maxDeg = deg; u = v; }
    }

    vector<int> candidates;
    for (int v : P) {
      if (find(g[u].begin(), g[u].end(), v) == g[u].end()) candidates.push_back(v);
    }

    for (int v : candidates) {
      R.push_back(v);
      vector<int> newP, newX;
      for (int w : P) if (find(g[v].begin(), g[v].end(), w) != g[v].end()) newP.push_back(w);
      for (int w : X) if (find(g[v].begin(), g[v].end(), w) != g[v].end()) newX.push_back(w);
      bk(R, newP, newX);
      R.pop_back();
      P.erase(find(P.begin(), P.end(), v));
      X.push_back(v);
    }
  }

  vector<int> solve() {
    best.clear();
    vector<int> R, P(n), X;
    iota(P.begin(), P.end(), 0);
    bk(R, P, X);
    return best;
  }
};
