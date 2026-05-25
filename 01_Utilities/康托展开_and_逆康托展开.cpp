// 康托展开 & 逆康托展开
// Category: 杂类 (Utilities)

// 康托展开: 排列 a (0~n-1) 的字典序排名 (0-based), 需 BIT 查已用数字
template<typename T>
i64 cantor(const vector<T> &a) {
  int n = a.size(); i64 rank = 0;
  Fenwick<int> bit(n);
  vector<i64> fact(n + 1, 1);
  for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i;
  for (int i = 0; i < n; i++) {
    rank += (a[i] - 1 - bit.sum(a[i])) * fact[n - 1 - i];
    bit.add(a[i], 1);
  }
  return rank;
}

// 逆康托展开: 排名 rank → 排列 (1-based, 需 BIT 二分)
vector<int> invCantor(int n, i64 rank) {
  Fenwick<int> bit(n);
  for (int i = 1; i <= n; i++) bit.add(i, 1);
  vector<i64> fact(n + 1, 1);
  for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i;
  vector<int> res(n);
  for (int i = 0; i < n; i++) {
    i64 cnt = rank / fact[n - 1 - i];
    rank %= fact[n - 1 - i];
    int pos = bit.select(cnt + 1);
    res[i] = pos + 1; // 1-based
    bit.add(pos + 1, -1);
  }
  return res;
}
