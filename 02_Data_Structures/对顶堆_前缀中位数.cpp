// 对顶堆 (前缀中位数)
// Category: 数据结构 (Data Structures)

template<typename T>
struct MedianHeap {
  priority_queue<T> left;                  // 大根堆 (较小的一半)
  priority_queue<T, vector<T>, greater<T>> right; // 小根堆 (较大的一半)
  void insert(T x) {
    if (left.empty() || x <= left.top()) left.push(x);
    else right.push(x);
    if (left.size() > right.size() + 1) {
      right.push(left.top());
      left.pop();
    }
    else if (right.size() > left.size()) {
      left.push(right.top());
      right.pop();
    }
  }
  T median() { return left.top(); } // 偶数个时返回左中位数
};
