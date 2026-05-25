// ============================================================
// Category: 计算几何 (Geometry)
// Template: 多边形 (Polygon)
// Description: 有向面积、点在多边形内、质心、简单多边形判定等。 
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


// 多边形有向面积 (逆时针为正)
template<typename T>
double polygon_area(const vector<Point2D<T>> &poly) {
  int n = poly.size(); T area = 0;
  for (int i = 0; i < n; i++) area += poly[i].cross(poly[(i + 1) % n]);
  return fabs(area) / 2;
}

// 多边形周长
template<typename T>
double polygon_perimeter(const vector<Point2D<T>> &poly) {
  int n = poly.size(); double res = 0;
  for (int i = 0; i < n; i++) res += (poly[i] - poly[(i + 1) % n]).len();
  return res;
}

// 点在多边形内判定: 射线法 (含边界)
template<typename T>
int point_in_polygon(const Point2D<T> &p, const vector<Point2D<T>> &poly) {
  int n = poly.size(), cnt = 0;
  for (int i = 0; i < n; i++) {
    auto a = poly[i], b = poly[(i + 1) % n];
    if (on_segment(p, a, b)) return 0; // 在边界上
    if (a.y > b.y) swap(a, b);
    if (p.y > a.y && p.y <= b.y && sgn((b - a).cross(p - a)) > 0) cnt ^= 1;
  }
  return cnt ? 1 : -1; // 1=内部 -1=外部
}

// 点在线段内: O(log n) (须保证凸包顶点逆时针排列)
template<typename T>
bool point_in_convex(const Point2D<T> &p, const vector<Point2D<T>> &hull) {
  int n = hull.size();
  if (ccw(hull[0], hull[1], p) < 0 || ccw(hull[0], hull[n - 1], p) > 0) return false;
  int lo = 1, hi = n - 1;
  while (lo < hi) {
    int mid = (lo + hi + 1) >> 1;
    if (ccw(hull[0], hull[mid], p) >= 0) lo = mid;
    else hi = mid - 1;
  }
  return ccw(hull[lo], hull[(lo + 1) % n], p) >= 0;
}
