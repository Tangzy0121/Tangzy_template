// 多项式除法/取模 (Polynomial Division)
// Category: 数学 (Mathematics)

vector<Z> polyDiv(const vector<Z>& a, const vector<Z>& b) {
  if (a.size() < b.size()) return {Z(0)};
  int n = a.size(), m = b.size();
  vector<Z> ar = a, br = b;
  reverse(ar.begin(), ar.end());
  reverse(br.begin(), br.end());
  ar.resize(n - m + 1);
  br.resize(n - m + 1);
  auto invBr = polyInv(br, n - m + 1);
  auto q = convolution(ar, invBr);
  q.resize(n - m + 1);
  reverse(q.begin(), q.end());
  return q;
}

vector<Z> polyMod(const vector<Z>& a, const vector<Z>& b) {
  if (a.size() < b.size()) return a;
  auto q = polyDiv(a, b);
  auto bq = convolution(b, q);
  vector<Z> r(b.size() - 1);
  for (int i = 0; i < (int)r.size(); i++) {
    r[i] = (i < (int)a.size() ? a[i] : Z(0))
         - (i < (int)bq.size() ? bq[i] : Z(0));
  }
  while (!r.empty() && r.back() == Z(0)) r.pop_back();
  return r;
}
