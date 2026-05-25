// 原根 & BSGS
// Category: 数学 (Mathematics)

i64 primitive_root(i64 p) { // p 为质数
  vector<i64> factors; i64 phi = p - 1, x = phi;
  for (i64 i = 2; i * i <= x; i++) {
    if (x % i == 0) {
      factors.push_back(i);
      while (x % i == 0) x /= i;
    }
  }
  if (x > 1) factors.push_back(x);
  for (i64 g = 2; g < p; g++) {
    bool ok = true;
    for (i64 f : factors) {
      if (Z(g).pow(phi / f) == 1) {
        ok = false;
        break;
      }
    }
    if (ok) return g;
  }
  return -1;
}

i64 BSGS(i64 a, i64 b, i64 p) { // a^x = b mod p
  i64 m = sqrt(p) + 1;
  unordered_map<i64, i64> mp;
  i64 cur = 1;
  for (i64 i = 0; i < m; i++) {
    if (!mp.count(cur)) mp[cur] = i;
    cur = cur * a % p;
  }
  i64 factor = Z(a).inv().pow(m).val();
  cur = b;
  for (i64 i = 0; i < m; i++) {
    if (mp.count(cur)) return i * m + mp[cur];
    cur = cur * factor % p;
  }
  return -1;
}
