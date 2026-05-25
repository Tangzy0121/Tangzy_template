// 常用工具函数
// Category: 杂类 (Utilities)

using i64 = long long;
using u64 = uint64_t;

i64 ceilDiv(i64 n, i64 m) {
  if (n >= 0) return (n + m - 1) / m;
  else return n / m;
}
i64 floorDiv(i64 n, i64 m) {
  if (n >= 0) return n / m;
  else return (n - m + 1) / m;
}

template<class T> void chmax(T &a, T b) { if (a < b) a = b; }
template<class T> void chmin(T &a, T b) { if (a > b) a = b; }

i64 sqrt(i64 n) {
  i64 s = sqrt(n);
  while (s * s > n) s--;
  while ((s + 1) * (s + 1) <= n) s++;
  return s;
}

int logi(int a, int b) {
  int t = 0; i64 v = 1;
  while (v < b) {
    v *= a;
    t++;
  }
  return t;
}
int llog(int a, int b) {
  if (a <= b) {
    int l = logi(a, b);
    return (l == 0 ? 0 : std::__lg(2 * l - 1));
  }
  int l = logi(b, a + 1) - 1; assert(l > 0);
  return -std::__lg(l);
}
