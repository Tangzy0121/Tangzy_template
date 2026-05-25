// 聚合队列 (Queue with Aggregation)
// Category: 数据结构 (Data Structures)

template<typename T, typename F>
struct AggQueue {
  vector<T> pref; vector<pair<T, T>> suf; F func;
  AggQueue(const F &f) : func(f) {}
  bool empty() { return pref.empty() && suf.empty(); }
  int size()  { return (int)pref.size() + (int)suf.size(); }
  void push(T t) {
    if (suf.empty()) suf.emplace_back(t, t);
    else suf.emplace_back(t, func(suf.back().second, t));
  }
  void pop() {
    if (!pref.empty()) {
      pref.pop_back();
      return;
    }
    assert(!suf.empty());
    if (suf.size() > 1) {
      pref.resize(suf.size() - 1);
      pref[0] = suf.back().first;
      for (int i = 1; i < (int)pref.size(); i++)
      pref[i] = func(suf[(int)suf.size() - 1 - i].first, pref[i - 1]);
    }
    suf.clear();
  }
  T get() {
    assert(!empty());
    if (pref.empty()) return suf.back().second;
    if (suf.empty()) return pref.back();
    return func(pref.back(), suf.back().second);
  }
};
