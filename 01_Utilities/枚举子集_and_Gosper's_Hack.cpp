// 枚举子集 & Gosper's Hack
// Category: 杂类 (Utilities)

// 枚举 mask 的所有子集 (降序, 包含空集)
void for_subsets(int mask) {
  for (int sub = mask; ; sub = (sub - 1) & mask) {
    // use sub
    if (sub == 0) break;
  }
}

// 枚举 mask 的所有非空真超集 (升序)
void for_supersets(int mask, int n) {
  for (int sup = mask; sup < (1 << n); sup = (sup + 1) | mask) {
    // use sup
  }
}

// Gosper's Hack: 枚举 n 元素中恰好 k 个为 1 的所有 bitmask (升序)
void ksubsets(int n, int k) {
  if (k == 0) { /* use 0 */ return; }
  for (int mask = (1 << k) - 1; mask < (1 << n); ) {
    // use mask
    int c = mask & -mask, r = mask + c;
    mask = (((r ^ mask) >> 2) / c) | r;
  }
}
