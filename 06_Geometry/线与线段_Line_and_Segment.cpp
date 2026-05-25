// 线与线段 (Line & Segment)
// Category: 计算几何 (Geometry)

const double eps = 1e-9;
template<typename T> int sgn(T x) { return (x > eps) - (x < -eps); }

// 点与直线位置: -1=逆时针 0=线上 1=顺时针
template<typename T>
int ccw(const Point2D<T> &a, const Point2D<T> &b, const Point2D<T> &c) {
  return sgn((b - a).cross(c - a));
}

// 点到直线距离
template<typename T>
double point_to_line(const Point2D<T> &p, const Point2D<T> &a, const Point2D<T> &b) {
  return abs((p - a).cross(b - a)) / (b - a).len();
}

// 点到线段距离
template<typename T>
double point_to_segment(const Point2D<T> &p, const Point2D<T> &a, const Point2D<T> &b) {
  if ((b - a).dot(p - a) < 0) return (p - a).len();
  if ((a - b).dot(p - b) < 0) return (p - b).len();
  return point_to_line(p, a, b);
}

// 点在线段上判定 (包含端点)
template<typename T>
bool on_segment(const Point2D<T> &p, const Point2D<T> &a, const Point2D<T> &b) {
  return sgn((p - a).cross(p - b)) == 0 && sgn((p - a).dot(p - b)) <= 0;
}

// 线段相交判定 (跨立实验 + 端点包含)
template<typename T>
bool segment_intersect(const Point2D<T> &a, const Point2D<T> &b,
const Point2D<T> &c, const Point2D<T> &d) {
  if (on_segment(a, c, d) || on_segment(b, c, d) || on_segment(c, a, b) || on_segment(d, a, b)) return true;
  return ccw(a, b, c) * ccw(a, b, d) < 0 && ccw(c, d, a) * ccw(c, d, b) < 0;
}

// 直线交点 (需确保不平行)
template<typename T>
Point2D<T> line_intersection(const Point2D<T> &a, const Point2D<T> &b,
const Point2D<T> &c, const Point2D<T> &d) {
  T denom = (b - a).cross(d - c);
  T t = (c - a).cross(d - c) / denom;
  return a + (b - a) * t;
}

// 点在直线上的投影
template<typename T>
Point2D<T> projection(const Point2D<T> &p, const Point2D<T> &a, const Point2D<T> &b) {
  return a + (b - a) * ((p - a).dot(b - a) / (b - a).len2());
}
