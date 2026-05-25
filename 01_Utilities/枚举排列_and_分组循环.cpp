// 枚举排列 & 分组循环
// Category: 杂类 (Utilities)

// --- 下一个排列 (next_permutation / prev_permutation) ---
// C++ 内置: next_permutation / prev_permutation

// 手写 next_permutation
bool next_perm(vector<int> &a) {
  int n = a.size(), i = n - 2;
  while (i >= 0 && a[i] >= a[i + 1]) i--;
  if (i < 0) return false;
  int j = n - 1;
  while (a[j] <= a[i]) j--;
  swap(a[i], a[j]);
  reverse(a.begin() + i + 1, a.end());
  return true;
}

// --- 枚举组合 ---
// 枚举 {0..n-1} 中选 k 个的所有组合
void for_combinations(int n, int k) {
  vector<int> mask(k);
  iota(mask.begin(), mask.end(), 0);
  do {
    // use mask (k elements, sorted)
    // 生成下一个: 从后往前找到第一个可以 +1 的位置
    int i = k - 1;
    while (i >= 0 && mask[i] == n - k + i) i--;
    if (i < 0) break;
    mask[i]++;
    for (int j = i + 1; j < k; j++) mask[j] = mask[j - 1] + 1;
  } while (true);
}

// --- 分组循环 (Group Cycle) ---
// 将序列 a[l..r) 循环左移: 对于每个 "轨道" 独立处理
// 例: [1,2,3,4,5] 左移2 → [3,4,5,1,2]
// 使用 reverse 实现 O(n)
void rotate_left(vector<int> &a, int l, int r, int k) {
  // 将 [l, l+k), [l+k, r) 交换 → 3次 reverse
  k %= (r - l);
  if (k == 0) return;
  reverse(a.begin() + l, a.begin() + l + k);
  reverse(a.begin() + l + k, a.begin() + r);
  reverse(a.begin() + l, a.begin() + r);
}

// --- 分组循环 (通用: Jump Algorithm) ---
// 排列置换的循环分解
// 每个置换可分解为若干个不相交的循环
// 例: p = [0,2,3,1] 表示 0→0, 1→2→3→1 两个循环
