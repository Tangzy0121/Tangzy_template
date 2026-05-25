// ============================================================
// Category: 计算几何 (Geometry)
// Template: 杂项几何 (Misc)
// Description: 最近点对 (分治 O(n log n))、整数几何辅助函数。 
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


// 最近点对 (分治 O(n log n)): 返回最近距离的平方
template<typename T>
T closest_pair(vector<Point2D<T>> pts) {
  sort(pts.begin(), pts.end());
  T best = numeric_limits<T>::max();
  auto update = [&](const Point2D<T> &a, const Point2D<T> &b) {
    best = min(best, (a - b).len2());
  };
  auto dc = [&](auto &self, int l, int r) {
    if (r - l <= 3) {
      for (int i = l; i <= r; i++) for (int j = i + 1; j <= r; j++) update(pts[i], pts[j]);
      sort(pts.begin() + l, pts.begin() + r + 1, [](auto &a, auto &b) { return a.y < b.y; });
      return;
    }
    int mid = (l + r) >> 1; T midx = pts[mid].x;
    self(self, l, mid); self(self, mid + 1, r);
    inplace_merge(pts.begin() + l, pts.begin() + mid + 1, pts.begin() + r + 1,
    [](auto &a, auto &b) { return a.y < b.y; });
    vector<Point2D<T>> strip;
    for (int i = l; i <= r; i++) {
      if (abs(pts[i].x - midx) * abs(pts[i].x - midx) < best) strip.push_back(pts[i]);
    }
    for (int i = 0; i < (int)strip.size(); i++) {
      for (int j = i + 1; j < (int)strip.size() && (strip[j].y - strip[i].y) * (strip[j].y - strip[i].y) < best; j++) {
        update(strip[i], strip[j]);
      }
    }
  };
  dc(dc, 0, pts.size() - 1);
  return best;
}

// 整数几何: 用 cross 比较极角 (避免浮点误差)
template<typename T>
bool polar_less(const Point2D<T> &a, const Point2D<T> &b) {
  bool ha = (a.y > 0 || (a.y == 0 && a.x > 0));
  bool hb = (b.y > 0 || (b.y == 0 && b.x > 0));
  if (ha != hb) return ha > hb;
  T c = a.cross(b); if (c != 0) return c > 0;
  return a.len2() < b.len2();
}

// 两线段距离
template<typename T>
double segment_distance(const Point2D<T> &a, const Point2D<T> &b,
const Point2D<T> &c, const Point2D<T> &d) {
  if (segment_intersect(a, b, c, d)) return 0;
  return min({point_to_segment(a, c, d), point_to_segment(b, c, d),
  point_to_segment(c, a, b), point_to_segment(d, a, b)});
}
