// 回滚莫队 (不删除莫队) — max/min 统计
// 例题: 洛谷 P5906 回滚莫队模板
// 给定序列 a[0..n-1], q 次询问区间中"最右位置与最左位置之差的最大值"
// 即 max { last[val] - first[val] } for val in [l, r]
// Category: 数据结构 (Data Structures)

struct RollbackMo {
  int n, block;
  struct Query { int l, r, id; };
  vector<Query> qs;

  RollbackMo(int n_, const vector<pair<int, int>> &queries) : n(n_), block(sqrt(n) + 1) {
    for (int i = 0; i < (int)queries.size(); i++)
      qs.push_back({queries[i].first, queries[i].second, i});
  }

  // 例题: first/left 用 0..n-1 记录每个值的最左出现
  //        right 用 0..n-1 记录最右出现
  // 答案 = max(right[val] - left[val])
  vector<int> solve(vector<int> &a) {
    int m = qs.size();
    vector<int> ans(m);
    sort(qs.begin(), qs.end(), [&](auto &x, auto &y) {
      int bx = x.l / block, by = y.l / block;
      if (bx != by) return bx < by;
      return x.r < y.r;
    });

    int mx = *max_element(a.begin(), a.end()) + 1;
    vector<int> left(mx, n), right(mx, -1); // 全局 (右端)
    vector<int> tmp_left(mx), tmp_right(mx); // 临时 (左端)

    for (int b = 0, i = 0; b <= (n - 1) / block && i < m; b++) {
      int br = min(n - 1, (b + 1) * block - 1);
      int r = br, cur_ans = 0;

      // 重置右端信息
      fill(left.begin(), left.end(), n);
      fill(right.begin(), right.end(), -1);

      for (; i < m && qs[i].l / block == b; i++) {
        auto [ql, qr, id] = qs[i];
        if (qr <= br) {
          // 询问完全在块内: 暴力
          int best = 0;
          for (int j = ql; j <= qr; j++) {
            int v = a[j];
            tmp_left[v] = min(tmp_left[v] == 0 ? n : tmp_left[v], j);
            tmp_right[v] = max(tmp_right[v], j);
            best = max(best, tmp_right[v] - tmp_left[v]);
          }
          for (int j = ql; j <= qr; j++)
            tmp_left[a[j]] = n, tmp_right[a[j]] = -1;
          ans[id] = best;
        } else {
          // 扩展右端点
          while (r < qr) {
            r++;
            int v = a[r];
            left[v] = min(left[v], r);
            right[v] = max(right[v], r);
            cur_ans = max(cur_ans, right[v] - left[v]);
          }
          // 临时扩展左端点
          int saved_ans = cur_ans;
          vector<pair<int, pair<int, int>>> rollback; // {val, {old_left, old_right}}
          for (int j = br; j >= ql; j--) {
            int v = a[j];
            rollback.push_back({v, {left[v], right[v]}});
            left[v] = min(left[v], j);
            right[v] = max(right[v], j);
            cur_ans = max(cur_ans, right[v] - left[v]);
          }
          ans[id] = cur_ans;
          // 回滚
          cur_ans = saved_ans;
          for (auto [v, old] : rollback)
            left[v] = old.first, right[v] = old.second;
        }
      }
    }
    return ans;
  }
};
