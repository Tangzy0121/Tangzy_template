// 前缀函数 (KMP / Prefix Function)
// Category: 字符串 (Strings)

vector<int> prefix_function(const string &s) {
  int n = s.size(); vector<int> pi(n);
  for (int i = 1; i < n; i++) {
    int j = pi[i - 1];
    while (j > 0 && s[i] != s[j]) j = pi[j - 1];
    if (s[i] == s[j]) j++;
    pi[i] = j;
  }
  return pi;
}
