// ============================================================
// Category: 数据结构 (Data Structures)
// Template: 字典树 (Trie) - 01 字典树 (XOR Trie)
// Description: 字典树 (Trie) - 01 字典树 (XOR Trie)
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


// 01 字典树 (XOR Trie)
struct Trie01 {
  // 30 适用于 1e9, 如果是 long long 改为 62
  static const int MAX_BIT = 30;

  struct Node {
    int son[2];
    int cnt = 0; // 子树叶子数（元素个数）
    int min_val = INT_MAX; // 子树最小值
    Node() { son[0] = son[1] = 0; }
  };
  vector<Node> nodes;

  Trie01() {
    nodes.emplace_back();
    nodes[0].min_val = INT_MAX;
  }

  // 辅助函数：输出二进制字符串
  string bin(int v) {
    string s = "";
    for (int i = MAX_BIT; i >= 0; i--) {
      s += to_string((v >> i) & 1);
    }
    return s;
  }

  // 插入 v
  int put(int v) {
    int p = 0;
    nodes[p].min_val = min(nodes[p].min_val, v);
    for (int i = MAX_BIT; i >= 0; i--) {
      int b = (v >> i) & 1;
      if (!nodes[p].son[b]) {
        nodes[p].son[b] = nodes.size();
        nodes.emplace_back();
      }
      p = nodes[p].son[b];
      nodes[p].cnt++;
      nodes[p].min_val = min(nodes[p].min_val, v);
    }
    return p;
  }

  // 删除 v (前提是 v 存在)
  void del(int v) {
    int p = 0;
    for (int i = MAX_BIT; i >= 0; i--) {
      p = nodes[p].son[(v >> i) & 1];
      nodes[p].cnt--;
    }
  }

  // 返回 v 与 trie 上所有数的最小异或值，trie 不能是空的
  int minXor(int v) {
    int ans = 0, p = 0;
    for (int i = MAX_BIT; i >= 0; i--) {
      int b = (v >> i) & 1;
      if (!nodes[p].son[b]) {
        ans |= (1 << i);
        b ^= 1;
      }
      p = nodes[p].son[b];
    }
    return ans;
  }

  // 返回 v 与 trie 上所有数的最大异或值，trie 不能是空的
  int maxXor(int v) {
    int ans = 0, p = 0;
    for (int i = MAX_BIT; i >= 0; i--) {
      int b = (v >> i) & 1;
      if (nodes[p].son[b ^ 1]) {
        ans |= (1 << i);
        b ^= 1;
      }
      p = nodes[p].son[b];
    }
    return ans;
  }

  // 返回 v 与 trie 上所有数的第 k 大异或值 (k 从 1 开始)
  // 如果 k 超过 trie 中元素个数，返回 0
  int maxXorKth(int v, int k) {
    int ans = 0, p = 0;
    for (int i = MAX_BIT; i >= 0; i--) {
      int b = (v >> i) & 1;
      int opposite = nodes[p].son[b ^ 1];
      if (opposite) {
        if (k <= nodes[opposite].cnt) {
          ans |= (1 << i);
          b ^= 1;
        }
        else {
          k -= nodes[opposite].cnt;
        }
      }
      p = nodes[p].son[b];
    }
    return ans;
  }

  // v 与 trie 上所有不超过 limit 的数的最大异或值
  // 不存在时返回 -1
  int maxXorWithLimitVal(int v, int limit) {
    int p = 0, ans = 0;
    if (nodes[p].min_val > limit) return -1;
    for (int i = MAX_BIT; i >= 0; i--) {
      int b = (v >> i) & 1;
      int opposite = nodes[p].son[b ^ 1];
      if (opposite && nodes[opposite].min_val <= limit) {
        ans |= (1 << i);
        b ^= 1;
      }
      p = nodes[p].son[b];
    }
    return ans;
  }

  // 求与 v 异或值 <= limit 的元素个数
  // 逻辑：改成求异或值 < limit + 1
  int countLimitXOR(int v, int high) {
    high++; // 改成严格小于 high+1
    int p = 0, cnt = 0;
    for (int i = MAX_BIT + 1; i >= 0; i--) { // 注意可能由于 high++ 进位，这里可以多看一位
      int b = (v >> i) & 1;
      if ((high >> i) & 1) {
        if (nodes[p].son[b]) cnt += nodes[nodes[p].son[b]].cnt;
        b ^= 1;
      }
      if (!nodes[p].son[b]) break;
      p = nodes[p].son[b];
    }
    return cnt;
  }

  // v 与 trie 上所有数异或不超过 limit 的最大异或值
  // 不存在时返回 -1
  int maxXorWithLimitXor(int v, int limit) {
    limit++;
    int last_p = -1, lastI = -2, lastAns = 0;
    int p = 0, ans = 0;
    for (int i = MAX_BIT; i >= 0; i--) {
      int b = (v >> i) & 1;
      if ((limit >> i) & 1) {
        if (nodes[p].son[b]) {
          last_p = nodes[p].son[b];
          lastI = i - 1;
          lastAns = ans;
        }
        if (nodes[p].son[b ^ 1]) ans |= (1 << i);
        b ^= 1;
      }
      if (!nodes[p].son[b]) break;
      p = nodes[p].son[b];
    }

    if (lastI < -1) return -1;

    ans = lastAns;
    p = last_p;
    for (int i = lastI; i >= 0; i--) {
      int b = (v >> i) & 1;
      if (nodes[p].son[b ^ 1]) {
        ans |= (1 << i);
        b ^= 1;
      }
      p = nodes[p].son[b];
    }
    return ans;
  }

  // 计算 trie 中所有元素与 xor_val 异或后的 mex
  // 需保证 trie 中无重复元素
  int mex(int xor_val = 0) {
    int mex_res = 0, p = 0;
    for (int i = MAX_BIT; i >= 0 && p; i--) {
      int b = (xor_val >> i) & 1;
      // 满二叉树判断：叶子节点数 == 2^i
      if (nodes[p].son[b] && nodes[nodes[p].son[b]].cnt == (1 << i)) {
        mex_res |= (1 << i);
        b ^= 1;
      }
      p = nodes[p].son[b];
    }
    return mex_res;
  }

  // EXTRA: 可持久化异或字典树
  // 返回新版本根节点下标
  int put_persistent(int p, int v, int k = MAX_BIT) {
    int u = nodes.size();
    nodes.push_back(nodes[p]);
    if (k < 0) {
      nodes[u].cnt++;
      return u;
    }
    int b = (v >> k) & 1;
    int nxt = put_persistent(nodes[u].son[b], v, k - 1);
    nodes[u].son[b] = nxt;
    nodes[u].cnt++; // 维护子树信息
    return u;
  }
};

// ==================== 以下为配套独立函数 ====================

// 完全图，边权为 a[v]^a[w]，求 MST (Boruvka 算法)
long long xorMST(vector<int>& a) {
  long long ans = 0;
  auto dfs = [&](auto&& self, vector<int>& arr, int p) -> void {
    if (arr.empty() || p < 0) return;
    vector<int> b[2];
    for (int v : arr) b[(v >> p) & 1].push_back(v);

    if (!b[0].empty() && !b[1].empty()) {
      Trie01 t; // 局部新建 Trie
      for (int v : b[0]) t.put(v);
      int min_xor = INT_MAX;
      for (int v : b[1]) min_xor = min(min_xor, t.minXor(v));
      ans += min_xor;
    }
    self(self, b[0], p - 1);
    self(self, b[1], p - 1);
  };
  dfs(dfs, a, Trie01::MAX_BIT);
  return ans;
}

// 数组最大异或对 (不用字典树，用哈希表 O(N logU))
int findMaximumXOR(const vector<int>& a) {
  int ans = 0;
  unordered_map<int, bool> seen;
  for (int i = Trie01::MAX_BIT; i >= 0; i--) {
    seen.clear();
    int mask = ans | (1 << i);
    for (int v : a) {
      v &= mask;
      if (seen.count(v ^ mask)) {
        ans = mask;
        break;
      }
      seen[v] = true;
    }
  }
  return ans;
}

// 哈希表做: 求任意 i < j 使得 a[i]^a[j] <= limit 的对数
long long countLimitXOR_Hash(const vector<int>& a, int limit) {
  unordered_map<int, int> cnt;
  for (int v : a) cnt[v]++;
  long long ans = 0;
  for (limit++; limit > 0; limit /= 2) {
    unordered_map<int, int> tmp = cnt;
    cnt.clear();
    for (auto [v, c] : tmp) {
      if (limit & 1) ans += 1LL * c * tmp[(limit - 1) ^ v];
      cnt[v >> 1] += c;
    }
  }
  return ans / 2;
}

// 哈希表做: 跳过后缀 0 优化版 (利用 __builtin_ctz)
long long countLimitXOR2_Hash(const vector<int>& a, int limit) {
  limit++;
  int p = __builtin_ctz(limit);
  unordered_map<int, int> cnt;
  for (int x : a) cnt[x >> p]++;
  limit >>= p;

  long long ans = 0;
  while (limit > 0) {
    limit--;
    int p = __builtin_ctz(limit);
    unordered_map<int, int> nxt;
    for (auto [x, c] : cnt) {
      if (cnt.count(x ^ limit)) ans += 1LL * c * cnt[x ^ limit];
      nxt[x >> p] += c;
    }
    cnt = nxt;
    limit >>= p;
  }
  return ans / 2;
}

// 造数据：构造 n 个数使得 01-Trie 节点最多
vector<int> generateMaxNodes01TrieData(int n, int maxV) {
  // bits.Len = 32 - __builtin_clz(x)
  int len_maxV = 32 - __builtin_clz(maxV);
  int len_n = 32 - __builtin_clz(n);
  int shift = len_maxV - len_n + 1;

  vector<int> a;
  a.reserve(n);
  for (int i = 0; (i << shift) <= maxV; i++) {
    a.push_back(i << shift);
  }
  for (int i = 0; a.size() < n; i++) {
    int v = ((i << 1) | 1) << (shift - 1);
    a.push_back(v);
  }
  return a;
}
