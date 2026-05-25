// 最小表示法 (Duval / Lyndon 分解)
// Category: 字符串 (Strings)

int minimal_rotation(const string &s) {
  int n = s.size(), i = 0, j = 1, k = 0;
  while (i < n && j < n && k < n) {
    char a = s[(i + k) % n], b = s[(j + k) % n];
    if (a == b) k++;
    else { if (a > b) i = i + k + 1; else j = j + k + 1;
    if (i == j) i++; k = 0; }
  }
  return min(i, j);
}
