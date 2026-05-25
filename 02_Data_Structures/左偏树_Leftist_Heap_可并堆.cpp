// 左偏树 (Leftist Heap / 可并堆)
// Category: 数据结构 (Data Structures)

template<typename T>
struct LeftistHeap {
  vector<T> val; vector<int> ls, rs, dist;
  LeftistHeap(int maxn) : val(maxn + 1), ls(maxn + 1), rs(maxn + 1), dist(maxn + 1) {}
  int push(const T &x) {
    int p = 1; while (val[p] != T()) p++; // 从 free list 取节点 (简化: 顺序分配)
    val[p] = x; ls[p] = rs[p] = 0; dist[p] = 1;
    return p;
  }
  int merge(int u, int v) {
    if (!u || !v) return u | v;
    if (val[u] > val[v]) swap(u, v); // 小根堆
    rs[u] = merge(rs[u], v);
    if (dist[ls[u]] < dist[rs[u]]) swap(ls[u], rs[u]);
    dist[u] = dist[rs[u]] + 1;
    return u;
  }
  T top(int p) { return val[p]; }
  int pop(int &p) { return p = merge(ls[p], rs[p]); }
};
