// ============================================================
// Category: 计算几何 (Geometry)
// Template: 圆 (Circle)
// Description: 圆与直线/圆交点, 切线, 最小圆覆盖 (Welzl 随机增量法 O(n))。 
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
struct Circle {
  Point2D<T> c;
  T r;
};

// 三点求外接圆
template<typename T>
Circle<T> circumcircle(const Point2D<T> &a, const Point2D<T> &b, const Point2D<T> &c) {
  T A = a.x - c.x, B = a.y - c.y, C = b.x - c.x, D = b.y - c.y;
  T E = A * (a.x + c.x) + B * (a.y + c.y), F = C * (b.x + c.x) + D * (b.y + c.y);
  T G = 2 * (A * (b.y - c.y) - B * (b.x - c.x));
  if (abs(G) < eps) return {0, 0, -1};
  Point2D<T> o((D * E - B * F) / G, (A * F - C * E) / G);
  return {o, (o - a).len()};
}

// 圆与直线交点
template<typename T>
vector<Point2D<T>> circle_line_intersection(const Circle<T> &circle,
const Point2D<T> &a, const Point2D<T> &b) {
  Point2D<T> pr = projection(circle.c, a, b);
  T d2 = (pr - circle.c).len2(), r2 = circle.r * circle.r;
  if (d2 > r2 + eps) return {};
  if (fabs(d2 - r2) < eps) return {pr};
  T offset = sqrt(r2 - d2);
  Point2D<T> dir = (b - a) / (b - a).len() * offset;
  return {pr - dir, pr + dir};
}

// 两圆交点
template<typename T>
vector<Point2D<T>> circle_circle_intersection(const Circle<T> &c1, const Circle<T> &c2) {
  T d2 = (c1.c - c2.c).len2(), d = sqrt(d2);
  if (d > c1.r + c2.r + eps || d < fabs(c1.r - c2.r) - eps) return {};
  if (fabs(d) < eps) return {}; // 同心圆
  T a = (c1.r * c1.r - c2.r * c2.r + d2) / (2 * d);
  T h2 = c1.r * c1.r - a * a;
  Point2D<T> mid = c1.c + (c2.c - c1.c) * (a / d);
  if (fabs(h2) < eps) return {mid};
  T h = sqrt(h2);
  Point2D<T> perp = (c2.c - c1.c).rotate90(1) * (h / d);
  return {mid - perp, mid + perp};
}

// 最小圆覆盖 (Welzl O(n) 期望)
template<typename T>
Circle<T> min_enclosing_circle(vector<Point2D<T>> pts) {
  shuffle(pts.begin(), pts.end(), rng);
  Circle<T> cir{Point2D<T>(), 0};
  for (int i = 0; i < (int)pts.size(); i++) {
    if ((pts[i] - cir.c).len2() <= cir.r * cir.r + eps) continue;
    cir = {pts[i], 0};
    for (int j = 0; j < i; j++) {
      if ((pts[j] - cir.c).len2() <= cir.r * cir.r + eps) continue;
      cir = {(pts[i] + pts[j]) / 2, (pts[i] - pts[j]).len() / 2};
      for (int k = 0; k < j; k++) {
        if ((pts[k] - cir.c).len2() <= cir.r * cir.r + eps) continue;
        cir = circumcircle(pts[i], pts[j], pts[k]);
      }
    }
  }
  return cir;
}
