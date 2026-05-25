// 数论基础 (Number Theory Foundations) - 约数枚举 (Divisor Enumeration)
// Category: 数学 (Mathematics)

constexpr int MX = 1000001;
vector<int> divisors[MX];
void init_divisors() {
  for (int i = 1; i < MX; i++) {
    for (int j = i; j < MX; j += i) divisors[j].push_back(i);
  }
}
