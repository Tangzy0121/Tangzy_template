// 自适应辛普森积分 (Adaptive Simpson)
// Category: 数学 (Mathematics)

double simpson(auto &&f, double l, double r) {
  return (r - l) / 6 * (f(l) + 4 * f((l + r) / 2) + f(r));
}
double asr(auto &&f, double l, double r, double eps, double A) {
  double mid = (l + r) / 2;
  double L = simpson(f, l, mid), R = simpson(f, mid, r);
  if (fabs(L + R - A) <= 15 * eps) return L + R + (L + R - A) / 15;
  return asr(f, l, mid, eps / 2, L) + asr(f, mid, r, eps / 2, R);
}
double Simpson(auto &&f, double l, double r, double eps = 1e-9) {
  return asr(f, l, r, eps, simpson(f, l, r));
}
