// 单调栈 / 单调队列
// Category: 数据结构 (Data Structures)

// 单调栈: 下一个更大元素 (维护递减栈)
vector<int> next_greater(const vector<int> &a) {
  int n = a.size(); vector<int> res(n, -1);
  vector<int> stk;
  for (int i = 0; i < n; i++) {
    while (!stk.empty() && a[stk.back()] < a[i]) {
      res[stk.back()] = i; stk.pop_back();
    }
    stk.push_back(i);
  }
  return res;
}

// 单调队列: 滑动窗口最小值 (维护递增队列)
template<typename T>
vector<T> sliding_min(const vector<T> &a, int k) {
  int n = a.size(); vector<T> res;
  deque<int> q; // 存下标
  for (int i = 0; i < n; i++) {
    while (!q.empty() && a[q.back()] >= a[i]) q.pop_back();
    q.push_back(i);
    while (q.front() <= i - k) q.pop_front();
    if (i >= k - 1) res.push_back(a[q.front()]);
  }
  return res;
}
