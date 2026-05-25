// ============================================================
// Category: 计算几何 (Geometry)
// Template: 半平面交 (Half-Plane Intersection)
// Description: 求 n 个半平面的交集, 返回凸多边形 (可能为空)。每条直线有向, 指向半平面的"内部"。 复杂度: O(n log n)。 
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
vector<Point2D<T>> halfplane_intersection(vector<pair<Point2D<T>, Point2D<T>>> lines) {
  // line = (a, b): 半平面在 a->b 的左侧
  int n = lines.size();
  sort(lines.begin(), lines.end(), [](auto &L, auto &R) {
    Point2D<T> va = L.second - L.first, vb = R.second - R.first;
    bool ha = (va.y > 0 || (va.y == 0 && va.x > 0));
    bool hb = (vb.y > 0 || (vb.y == 0 && vb.x > 0));
    if (ha != hb) return ha > hb;
    T c = va.cross(vb);
    return c != 0 ? c > 0 : va.cross(R.second - L.first) < 0;
  });
  // 双端队列维护
  deque<int> q; vector<Point2D<T>> its(n);
  for (int i = 0; i < n; i++) {
    while ((int)q.size() >= 2 && ccw(lines[i].first, lines[i].second, its[q.size() - 2]) <= 0) q.pop_back();
    while ((int)q.size() >= 2 && ccw(lines[i].first, lines[i].second, its[q[0]]) <= 0) q.pop_front();
    if (!q.empty()) its[q.size() - 1] = line_intersection(lines[q.back()].first, lines[q.back()].second,
    lines[i].first, lines[i].second);
    q.push_back(i);
  }
  // 首尾交点
  while ((int)q.size() >= 2 && ccw(lines[q[0]].first, lines[q[0]].second, its[q.size() - 2]) <= 0) q.pop_back();
  if (q.size() < 3) return {}; // 无界或退化
  vector<Point2D<T>> poly;
  for (int i = 0; i < (int)q.size(); i++) poly.push_back(line_intersection(
  lines[q[i]].first, lines[q[i]].second,
  lines[q[(i+1) % q.size()]].first, lines[q[(i+1) % q.size()]].second));
  return poly;
}
