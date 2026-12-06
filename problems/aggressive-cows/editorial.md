## 思路分析

题目要求将 $m$ 头牛放入 $n$ 个给定坐标的牛舍，使得“任意两头牛之间的最小距离”尽可能大——典型的**最大值最小化 / 最小值最大化**问题，采用**二分答案 + 贪心检验**解决。

首先将牛舍坐标从小到大排序，即 $x_0 \le x_1 \le \cdots \le x_{n-1}$。

假设我们需要判断最小距离 $\text{mid}$ 是否可行（即能否放下至少 $m$ 头牛，使相邻两头牛间距都 $\ge \text{mid}$）：
- **贪心检验策略**：第一头牛一定要放在最左侧的牛舍 $x_0$ 中，随后从左往右扫描牛舍，只要当前牛舍与上一头牛的坐标差 $\ge \text{mid}$，就立刻放入下一头牛，并更新 `last = x[i]`。最终检查放下的牛总数是否 $\ge m$。
- **贪心正确性**：假设存在一种合法放法，把我们的贪心放法与它从左到右逐头对比——由于每步都挑选尽量靠左的可用位置，贪心放置的第 $j$ 头牛的位置总是不晚于（$\le$）任意合法方案的第 $j$ 头牛，给后续牛留下的空间一定更大。因此只要存在合法方案，贪心必然能成功放下 $m$ 头牛。

显然，若距离 $d$ 可行，则所有比 $d$ 更小的距离也都可行；可行距离构成一段前缀 $[0, \text{ans}]$，直接在其上二分出最大的可行 $\text{mid}$ 即可。

## 易错点与细节

- **牛舍坐标未保证有序**：输入中的 $x_i$ 不一定有序，二分前必须先 `sort`！
- **二分逻辑方向**：当 `check(mid)` 成立时，说明距离 $\text{mid}$ 可行，我们要继续尝试**更大**的距离，因此更新 `ans = mid; l = mid + 1;`；反之则缩小上界 `r = mid - 1;`。
- **初值与边界**：第 $1$ 头牛放进去时计数器 `sum` 应初始化为 $1$（不是 $0$），且遍历从下标 $1$ 开始；二分上界至少覆盖 $\max x_i - \min x_i \le 10^9$。

## 复杂度分析

- **时间复杂度**：排序耗时 $O(n \log n)$，二分值域 $V = 10^9$ 共需 $\log_2 V \approx 30$ 次判定，每次检验遍历牛舍 $O(n)$，总时间复杂度为 $O(n \log n + n \log V)$。
- **空间复杂度**：$O(n)$。

## 参考代码

```cpp
#include <bits/stdc++.h>

using i64 = long long;

void solve() {
    int n, m;
    std::cin >> n >> m;

    std::vector<int> x(n);
    for (auto &i : x) std::cin >> i;

    std::ranges::sort(x); // 必须先对牛舍坐标升序排序

    i64 l = 0, r = 1e9, ans = 0;

    auto check = [&] (i64 mid) {
        int sum = 1; // 第 1 头牛贪心放在最左端 x[0]
        int last = x[0];
        for (int i = 1; i < n; ++i) {
            if (x[i] - last >= mid) {
                sum++;
                last = x[i];
            }
        }
        return sum >= m;
    };

    while (l <= r) {
        i64 mid = l + (r - l) / 2;

        if (check(mid)) {
            l = mid + 1; // mid 可行，尝试更大的最小间距
            ans = mid;
        } else {
            r = mid - 1;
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
