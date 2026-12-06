## 思路分析

要求切割出 $k$ 条**等长**绳子的最大单条长度，这是一个典型的**实数二分答案**问题。

假设目标单条长度为 $\text{mid} > 0$，那么第 $i$ 条长度为 $a_i$ 的绳子最多可以切出 $\lfloor a_i / \text{mid} \rfloor$ 段（切剩下的余料无法拼接）。所有绳子共可切出：

$$S(\text{mid}) = \sum_{i=1}^{n} \left\lfloor \frac{a_i}{\text{mid}} \right\rfloor$$

随着 $\text{mid}$ 增大，每条绳子能切出的段数只会减少或不变，因此 $S(\text{mid})$ 具有单调不增性，满足二分的判定条件：若 $S(\text{mid}) \ge k$，说明 $\text{mid}$ 可行，答案还可以尝试更大（抬高左界 $l = \text{mid}$）；否则说明 $\text{mid}$ 过长，需要减小（压低右界 $r = \text{mid}$）。

在区间 $[0, 10^8]$ 上做固定次数（例如 $100$ 次）的实数二分，最终区间长度缩小至 $10^8 / 2^{100} \approx 7.9 \times 10^{-23}$，远超题目 $10^{-6}$ 的误差精度要求。

## 易错点与细节

- **`sum` 的整数溢出与类型转换**：当二分初段 `mid` 较小，或某组数据出现极大 $a_i$ 与极小 `mid` 相除时，`rope[i] / mid` 累加和可能超过 32 位 `int` 上限！将累加变量改为 `long long`（`i64`）并显式写 `static_cast<i64>(rope[i] / mid)` 可彻底杜绝溢出与隐式浮点转整型的警告。
- **避免无限循环**：实数二分不要用 `while (r - l > eps)` 当迭代条件（当答案极大而 `eps` 过小时会因 `double` 有效数字不足死循环），固定迭代 $100$ 次是最稳妥的做法。
- **输出精度**：使用 `std::fixed << std::setprecision(10)` 保证小数位数充足，不会被科学计数法或默认 $6$ 位有效数字坑到。

## 复杂度分析

- **时间复杂度**：记二分迭代次数 $I = 100$，每次检验遍历 $n$ 条绳子耗时 $O(n)$，总时间复杂度为 $O(n I)$。
- **空间复杂度**：$O(n)$。

## 参考代码

```cpp
#include <bits/stdc++.h>

using i64 = long long;

void solve() {
    int n, k;
    std::cin >> n >> k;

    std::vector<double> rope(n);
    for (auto &i : rope) std::cin >> i;

    double l = 0.0, r = 1e8, ans = 0;

    auto check = [&] (double mid) {
        if (mid <= 0) return true;
        i64 sum = 0; // 用 64 位整数累加段数，防止 mid 较小时溢出 int
        for (int i = 0; i < n; ++i) {
            sum += static_cast<i64>(rope[i] / mid);
        }
        return sum >= k;
    };

    // 固定迭代 100 次，精度远高于 1e-6 且不会因浮点误差死循环
    for (int i = 0; i < 100; ++i) {
        double mid = l + (r - l) / 2.0;
        if (check(mid)) {
            l = mid;
            ans = mid;
        } else {
            r = mid;
        }
    }

    std::cout << std::fixed << std::setprecision(10) << ans << '\n';
}

int main() {
    std::ios::sync_with_stdio(0);
    std::cin.tie(0);

    solve();
    return 0;
}
```
