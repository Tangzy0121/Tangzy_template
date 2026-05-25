// 模拟退火 (Simulated Annealing)
// 用于求近似最优解, 尤其是非凸/离散优化
// Category: 杂类 (Utilities)

using f64 = double;

// 框架: 从初始状态开始, 随机扰动, 以一定概率接受更差解
f64 simulated_annealing() {
  auto energy = [&]() -> f64 { /* 目标函数: 越小越好 */ return 0; };
  auto neighbor = [&]() { /* 随机扰动当前状态 */ };

  f64 T = 2000, T_end = 1e-14, cooling = 0.993;
  f64 cur_energy = energy();

  while (T > T_end) {
    auto saved = /* 保存当前状态 */ 0;
    neighbor();
    f64 new_energy = energy();
    f64 delta = new_energy - cur_energy;
    // delta < 0 更好, 一定接受; delta >= 0 以 exp(-delta/T) 概率接受
    if (delta < 0 || exp(-delta / T) > (f64)rand() / RAND_MAX) {
      cur_energy = new_energy;
    } else {
      /* 恢复 saved 状态 */
    }
    T *= cooling;
  }
  return cur_energy;
}

// 经典例题: 洛谷 P1337 吊打XXX — 求 n 个带重物平衡点
// 能量 = sum_{i} weight_i * dist(point, target_i)
// 扰动: 随机偏移坐标
