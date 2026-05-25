// ============================================================
// Category: 数据结构 (Data Structures)
// Template: 扫描线 (矩形面积并)
// Description: 线段树维护扫描线, O(n log n) 求 n 个矩形的面积并 / 周长并。 核心：离散化 y 坐标, 水平扫描每个矩形[x1,x2, y1,y2], 线段树维护当前 x 位置的 y 覆盖长度。 
// ============================================================

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using f32 = double;
using u32 = uint32_t;
using i64 = int64_t;
using u64 = uint64_t;
using f64 = double;
using f80 = long double;
using f128 = __float128;
using i128 = __int128_t;
using u128 = __uint128_t;

using namespace std;


struct ScanLine {
  struct Event {
    i64 x, y1, y2;
    int type;
  };
  vector<Event> events; vector<i64> ys;
  void add_rect(i64 x1, i64 y1, i64 x2, i64 y2) {
    events.push_back({
      x1, y1, y2, 1});
      events.push_back({x2, y1, y2, -1;
    });
    ys.push_back(y1); ys.push_back(y2);
  }
  i64 area() {
    sort(events.begin(), events.end(), [](auto &a, auto &b) { return a.x < b.x; });
    sort(ys.begin(), ys.end()); ys.erase(unique(ys.begin(), ys.end()), ys.end());
    int m = ys.size();
    vector<i64> cover(m * 4), len(m * 4);
    auto update = [&](auto &self, int p, int l, int r, int L, int R, int v) {
      if (L <= l && r <= R) cover[p] += v;
      else { int mid = (l + r) >> 1;
        if (L <= mid) self(self, p*2, l, mid, L, R, v);
        if (R > mid) self(self, p*2+1, mid+1, r, L, R, v);
      }
      len[p] = (cover[p] > 0) ? ys[r+1] - ys[l]
      : (l == r ? 0 : len[p*2] + len[p*2+1]);
    };
    i64 total = 0;
    for (int i = 0; i + 1 < (int)events.size(); i++) {
      int L = lower_bound(ys.begin(), ys.end(), events[i].y1) - ys.begin();
      int R = lower_bound(ys.begin(), ys.end(), events[i].y2) - ys.begin() - 1;
      update(update, 1, 0, m-2, L, R, events[i].type);
      total += len[1] * (events[i+1].x - events[i].x);
    }
    return total;
  }
};
