// ============================================================
// Category: 计算几何 (Geometry)
// Template: 凸包 (Convex Hull)
// Description: 凸包 (Convex Hull)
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
vector<Point2D<T>> convex_hull(vector<Point2D<T>> pts) {
  sort(pts.begin(), pts.end());
  vector<Point2D<T>> hull;
  for (int phase = 0; phase < 2; phase++) {
    int start = hull.size();
    for (auto &p : pts) {
      while ((int)hull.size() >= start + 2) {
        auto &a = hull[hull.size() - 2], &b = hull.back();
        if (ccw(a, b, p) > 0) break; // > 0 保留共线; >= 0 删除共线
        hull.pop_back();
      }
      hull.push_back(p);
    }
    hull.pop_back(); reverse(pts.begin(), pts.end());
  }
  return hull;
}

// 旋转卡壳: 凸包最远点对距离 (平方)
template<typename T>
T rotating_calipers(const vector<Point2D<T>> &hull) {
  int n = hull.size(); if (n <= 1) return 0;
  T maxd = 0; int j = 1;
  for (int i = 0; i < n; i++) {
    while ((hull[(i + 1) % n] - hull[i]).cross(hull[(j + 1) % n] - hull[j]) >= 0) j = (j + 1) % n;
    maxd = max({maxd, (hull[i] - hull[j]).len2(), (hull[(i+1)%n] - hull[j]).len2()});
  }
  return maxd;
}

// Minkowski 和
template<typename T>
vector<Point2D<T>> minkowski_sum(const vector<Point2D<T>> &a, const vector<Point2D<T>> &b) {
  int n = a.size(), m = b.size(); vector<Point2D<T>> res;
  int i = 0, j = 0;
  while (i < n && j < m) {
    res.push_back(a[i] + b[j]);
    T c = (a[(i+1)%n] - a[i]).cross(b[(j+1)%m] - b[j]);
    if (c >= 0) i++; if (c <= 0) j++;
  }
  return res;
}
