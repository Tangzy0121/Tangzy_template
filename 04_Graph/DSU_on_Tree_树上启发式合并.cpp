// DSU on Tree (树上启发式合并 / Sack)
// 例题: CF600E Lomsat gelral
// 对每个子树, 求出现次数最多的颜色编号之和 (众数之和)
// O(n log n)
// Category: 图论 (Graph Theory)

// 维护全局: cnt[color] = 颜色出现次数, max_cnt = 当前最大次数, sum = 众数颜色之和
int max_cnt = 0;
i64 sum = 0;
vector<int> cnt;

void add(int u, int fa, int skip, const vector<int> &col,
         const vector<vector<int>> &g) {
  int c = col[u]; cnt[c]++;
  if (cnt[c] > max_cnt) max_cnt = cnt[c], sum = c;
  else if (cnt[c] == max_cnt) sum += c;
  for (int v : g[u]) if (v != fa && v != skip)
    add(v, u, skip, col, g);
}
void remove(int u, int fa, const vector<int> &col,
            const vector<vector<int>> &g) {
  cnt[col[u]]--;
  for (int v : g[u]) if (v != fa) remove(v, u, col, g);
}

void dfs1(int u, int fa, vector<int> &sz, vector<int> &son,
          const vector<vector<int>> &g) {
  sz[u] = 1;
  for (int v : g[u]) if (v != fa) {
    dfs1(v, u, sz, son, g); sz[u] += sz[v];
    if (sz[v] > sz[son[u]]) son[u] = v;
  }
}
void dfs2(int u, int fa, bool keep, vector<i64> &ans,
          const vector<int> &col, const vector<vector<int>> &g,
          const vector<int> &sz, const vector<int> &son) {
  for (int v : g[u]) if (v != fa && v != son[u]) dfs2(v, u, false, ans, col, g, sz, son);
  if (son[u]) dfs2(son[u], u, true, ans, col, g, sz, son);
  add(u, fa, son[u], col, g);   // 轻儿子和自己
  ans[u] = sum;
  if (!keep) {
    remove(u, fa, col, g);
    max_cnt = sum = 0;
  }
}
// 使用:
// cnt.resize(max_color+1); dfs1(1,0,sz,son,g); dfs2(1,0,true,ans,col,g,sz,son);
