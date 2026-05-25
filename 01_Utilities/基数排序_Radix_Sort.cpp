// 基数排序 (Radix Sort)
// O(n) 排序 32/64 位整数, 适用于值域较大时
// Category: 杂类 (Utilities)

namespace Radix {
  // 32位基数排序: 2 passes (16-bit each)
  template<typename T, typename = enable_if_t<is_integral_v<T> && sizeof(T) <= 4>>
  void sort(vector<T> &a) {
    if (a.empty()) return;
    int n = a.size();
    vector<T> b(n);
    vector<int> cnt(65536);
    // 低16位
    for (T x : a) cnt[x & 65535]++;
    for (int i = 1; i < 65536; i++) cnt[i] += cnt[i - 1];
    for (int i = n - 1; i >= 0; i--) b[--cnt[a[i] & 65535]] = a[i];
    // 高16位
    fill(cnt.begin(), cnt.end(), 0);
    for (T x : b) cnt[(x >> 16) & 65535]++;
    for (int i = 1; i < 65536; i++) cnt[i] += cnt[i - 1];
    for (int i = n - 1; i >= 0; i--) a[--cnt[(b[i] >> 16) & 65535]] = b[i];
    // 处理负数: 同时做符号位翻转 (用于有符号整数)
    if constexpr (is_signed_v<T>) {
      int neg = n - 1;
      while (neg >= 0 && a[neg] >= 0) neg--;
      if (neg >= 0) {
        vector<T> negs(a.begin(), a.begin() + neg + 1);
        a.erase(a.begin(), a.begin() + neg + 1);
        a.insert(a.end(), negs.begin(), negs.end());
      }
    }
  }
  // 64位基数排序: 4 passes (16-bit each)
  template<typename T, typename = enable_if_t<is_integral_v<T> && sizeof(T) == 8>>
  void sort64(vector<T> &a) {
    if (a.empty()) return;
    int n = a.size();
    vector<T> b(n);
    vector<int> cnt(65536);
    // 4 passes
    for (int shift = 0; shift < 64; shift += 16) {
      fill(cnt.begin(), cnt.end(), 0);
      for (T x : a) cnt[(x >> shift) & 65535]++;
      for (int i = 1; i < 65536; i++) cnt[i] += cnt[i - 1];
      for (int i = n - 1; i >= 0; i--) b[--cnt[(a[i] >> shift) & 65535]] = a[i];
      swap(a, b);
    }
    if constexpr (is_signed_v<T>) {
      int neg = n - 1;
      while (neg >= 0 && a[neg] >= 0) neg--;
      if (neg >= 0) {
        vector<T> negs(a.begin(), a.begin() + neg + 1);
        a.erase(a.begin(), a.begin() + neg + 1);
        a.insert(a.end(), negs.begin(), negs.end());
      }
    }
  }
}
