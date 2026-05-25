// ============================================================
// Category: 数据结构 (Data Structures)
// Template: KD-Tree (k 维树)
// Description: KD-Tree (k 维树)
// ============================================================

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using f32 = double;
using u32 = uint32_t;
using i64 = int64_t;
using u64 = uint64_t;
using f64 = double;
using f80 = long double;
using f128 = __float128;
using i128 = __int128_t;
using u128 = __uint128_t;

using namespace std;


template<typename T>
struct KDTree {
  struct Node {
    Point2D<T> pt;
    int l, r, sz;
    T xMin, xMax, yMin, yMax;
  };

  vector<Node> tr;
  vector<Point2D<T>> pts;
  int root;

  KDTree() : root(-1) {}

  int build(int l, int r, int dep) {
    if (l > r) return -1;
    int mid = (l + r) >> 1;
    if (dep & 1) {
      nth_element(pts.begin() + l, pts.begin() + mid, pts.begin() + r + 1,
        [](auto& a, auto& b) { return a.y < b.y; });
    } else {
      nth_element(pts.begin() + l, pts.begin() + mid, pts.begin() + r + 1,
        [](auto& a, auto& b) { return a.x < b.x; });
    }
    int idx = tr.size();
    tr.push_back({pts[mid], -1, -1, r - l + 1,
      pts[mid].x, pts[mid].x, pts[mid].y, pts[mid].y});
    int lc = build(l, mid - 1, dep + 1);
    int rc = build(mid + 1, r, dep + 1);
    tr[idx].l = lc; tr[idx].r = rc;
    if (lc != -1) {
      tr[idx].xMin = min(tr[idx].xMin, tr[lc].xMin);
      tr[idx].xMax = max(tr[idx].xMax, tr[lc].xMax);
      tr[idx].yMin = min(tr[idx].yMin, tr[lc].yMin);
      tr[idx].yMax = max(tr[idx].yMax, tr[lc].yMax);
    }
    if (rc != -1) {
      tr[idx].xMin = min(tr[idx].xMin, tr[rc].xMin);
      tr[idx].xMax = max(tr[idx].xMax, tr[rc].xMax);
      tr[idx].yMin = min(tr[idx].yMin, tr[rc].yMin);
      tr[idx].yMax = max(tr[idx].yMax, tr[rc].yMax);
    }
    return idx;
  }

  void init(vector<Point2D<T>> _pts) {
    pts = move(_pts); tr.clear();
    root = build(0, (int)pts.size() - 1, 0);
  }

  T minDist2(int idx, const Point2D<T>& q) {
    T dx = max({T(0), tr[idx].xMin - q.x, q.x - tr[idx].xMax});
    T dy = max({T(0), tr[idx].yMin - q.y, q.y - tr[idx].yMax});
    return dx * dx + dy * dy;
  }

  T nearest(int idx, const Point2D<T>& q, T best) {
    if (idx == -1) return best;
    T d2 = (tr[idx].pt - q).len2();
    if (d2 < best) best = d2;
    int lc = tr[idx].l, rc = tr[idx].r;
    T dl = (lc != -1) ? minDist2(lc, q) : numeric_limits<T>::max();
    T dr = (rc != -1) ? minDist2(rc, q) : numeric_limits<T>::max();
    if (dl < dr) {
      best = nearest(lc, q, best);
      if (dr < best) best = nearest(rc, q, best);
    } else {
      best = nearest(rc, q, best);
      if (dl < best) best = nearest(lc, q, best);
    }
    return best;
  }

  T nearest(const Point2D<T>& q) {
    return nearest(root, q, numeric_limits<T>::max());
  }

  int rangeCount(int idx, T x1, T x2, T y1, T y2) {
    if (idx == -1) return 0;
    if (tr[idx].xMax < x1 || tr[idx].xMin > x2 ||
        tr[idx].yMax < y1 || tr[idx].yMin > y2) return 0;
    if (tr[idx].xMin >= x1 && tr[idx].xMax <= x2 &&
        tr[idx].yMin >= y1 && tr[idx].yMax <= y2) return tr[idx].sz;
    int ans = 0;
    if (tr[idx].pt.x >= x1 && tr[idx].pt.x <= x2 &&
        tr[idx].pt.y >= y1 && tr[idx].pt.y <= y2) ans = 1;
    return ans + rangeCount(tr[idx].l, x1, x2, y1, y2)
               + rangeCount(tr[idx].r, x1, x2, y1, y2);
  }
};
