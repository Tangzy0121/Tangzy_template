// ============================================================
// Category: 计算几何 (Geometry)
// Template: 二维点/向量 (Point2D)
// Description: 二维点/向量 (Point2D)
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
struct Point2D {
  T x, y;
  Point2D(T x_ = 0, T y_ = 0) : x(x_), y(y_) {}
  Point2D operator+(const Point2D &rhs) const { return {x + rhs.x, y + rhs.y}; }
  Point2D operator-(const Point2D &rhs) const { return {x - rhs.x, y - rhs.y}; }
  Point2D operator*(T k) const { return {x * k, y * k}; }
  Point2D operator/(T k) const { return {x / k, y / k}; }
  T dot(const Point2D &rhs) const { return x * rhs.x + y * rhs.y; }
  T cross(const Point2D &rhs) const { return x * rhs.y - y * rhs.x; }
  T len2() const { return x * x + y * y; }
  double len() const { return sqrt(len2()); }
  double angle() const { return atan2(y, x); }
  Point2D rotate(double theta) const {
    double c = cos(theta), s = sin(theta);
    return {x * c - y * s, x * s + y * c};
  }
  Point2D rotate90(int dir = 1) const { return {-dir * y, dir * x}; }
  bool operator<(const Point2D &rhs) const { return x < rhs.x || (x == rhs.x && y < rhs.y); }
  bool operator==(const Point2D &rhs) const { return x == rhs.x && y == rhs.y; }
  friend ostream& operator<<(ostream &os, const Point2D &p) { return os << "(" << p.x << ", " << p.y << ")"; }
};

// 极角排序: 按半平面 (上半平面优先), 同半平面按叉积
auto polar_sort = [](const auto &a, const auto &b) {
  bool ha = (a.y > 0 || (a.y == 0 && a.x > 0));
  bool hb = (b.y > 0 || (b.y == 0 && b.x > 0));
  if (ha != hb) return ha > hb;
  T c = a.cross(b);
  return c != 0 ? c > 0 : a.len2() < b.len2();
};
