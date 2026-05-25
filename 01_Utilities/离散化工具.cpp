// 离散化工具
// Category: 杂类 (Utilities)

template<typename T>
vector<int> compress(vector<T> &a) {
  vector<T> vals = a;
  sort(vals.begin(), vals.end());
  vals.erase(unique(vals.begin(), vals.end()), vals.end());
  vector<int> res(a.size());
  for (int i = 0; i < (int)a.size(); i++)
  res[i] = lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin();
  return res;
}
