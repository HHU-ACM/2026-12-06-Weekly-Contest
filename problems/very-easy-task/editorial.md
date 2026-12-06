## 思路分析

不妨通过交换保证 $x \le y$（即第一台机器更快或两台一样快）。

一开始只有 $1$ 份原件，因此第一份复印件产出前，同时最多只能运转一台机器。为了让另一台机器尽早参与并行复印，**贪心策略**是先用较快的机器在 $x$ 秒内印出第 $1$ 份复印件；从第 $x$ 秒起，手头同时拥有原件和第 $1$ 份复印件，此后两台机器均可全速并行，彼此互不耽误。

直接从时间维度**二分答案** $\text{mid}$：检验在 $\text{mid}$ 秒内两台机器一共最多能印出多少份复印件：
- 当 $\text{mid} < x$ 时，一份也来不及印完，产出为 $0$；
- 当 $\text{mid} \ge x$ 时，较快机器工作满 $\text{mid}$ 秒可印 $\lfloor \text{mid}/x \rfloor$ 份，较慢机器从第 $x$ 秒起工作 $\text{mid} - x$ 秒可印 $\lfloor (\text{mid} - x)/y \rfloor$ 份。

总产出 $\text{cnt}(\text{mid}) = \lfloor \text{mid}/x \rfloor + \lfloor (\text{mid} - x)/y \rfloor$ 关于 $\text{mid}$ 单调不减，满足二分条件，求最小的满足 $\text{cnt}(\text{mid}) \ge n$ 的整数 $\text{mid}$ 即可。

## 易错点与细节

- **二分上界与防溢出**：答案不超过只用较快机器全部印完所需的时间 $n \cdot x \le 2 \times 10^9$（或 $n \cdot \min(x, y)$），将上界设为 `1LL * n * x` 可避免使用 `LLONG_MAX` 时潜在的加法/运算溢出风险；求中点务必写 `l + (r - l) / 2`。
- **`mid < x` 的负数除法陷阱**：在 `check` 函数中显式判断 `if (mid < x) return false;`，避免 `(mid - x) / y` 在部分语言（如 Python 向下取整）中产生 `-1` 导致算错份数。
- **使用 64 位整数**：虽然本题答案最大 $2 \times 10^9$ 勉强在 `int` 内，但中间计算建议统一使用 `long long`。

## 复杂度分析

- **时间复杂度**：二分范围为 $[0, n \cdot \min(x, y)]$，单次检验 $O(1)$，总时间复杂度为 $O(\log(n \cdot \min(x, y)))$，仅约 $31$ 次判定。
- **空间复杂度**：$O(1)$。

## 参考代码

```cpp
#include <bits/stdc++.h>

using i64 = long long;

void solve() {
    int n, x, y;
    std::cin >> n >> x >> y;
    if (x > y) std::swap(x, y); // 钦定 x 为较快机器的耗时

    i64 l = 0, r = 1LL * n * x, ans = r;

    auto check = [&] (i64 mid) {
        if (mid < x) return false; // 第 1 份尚未印出
        i64 cnt = mid / x + (mid - x) / y;
        return cnt >= n;
    };

    while (l <= r) {
        i64 mid = l + (r - l) / 2;

        if (check(mid)) {
            r = mid - 1;
            ans = mid;
        } else {
            l = mid + 1;
        }
    }

    std::cout << ans << '\n';
}

int main() {
    std::ios::sync_with_stdio(0);
    std::cin.tie(0);

    solve();
    return 0;
}
```
