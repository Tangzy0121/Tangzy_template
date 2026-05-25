// 类型别名与基础算法
// Category: 杂类 (Utilities)

template <typename T> using MinHeap = priority_queue<T, vector<T>, greater<T>>;
template <typename T> using MaxHeap = priority_queue<T, vector<T>>;

template<typename T>
int lis(const vector<T>& a) {
  vector<T> u;
  for (const T& x : a) {
    auto it = lower_bound(u.begin(), u.end(), x);
    if (it == u.end()) u.push_back(x);
    else *it = x;
  }
  return (int)u.size();
}
