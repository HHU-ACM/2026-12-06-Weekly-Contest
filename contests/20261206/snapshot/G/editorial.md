## 思路分析

先把 $n$ 件商品的价格**从大到小**排序，记为 $v_0 \ge v_1 \ge \cdots \ge v_{n-1}$。

对于一次询问 $(x, y)$，题目允许顾客在**单次购买至少 $x$ 件商品**时免费获得其中最便宜的 $y$ 件。思考两点贪心性质：
1. **恰好买 $x$ 件最划算**：如果购买的数量多于 $x$ 件，那么我们可以把多余的那部分最便宜的商品剔除，直到只剩 $x$ 件。此时剩下 $x$ 件中最便宜的 $y$ 件只会不减反增（更值钱）。因此最优购买数一定是恰好 $x$ 件。
2. **选最贵的 $x$ 件最优**：在所有包含 $x$ 件商品的选法中，把所选商品按价格从高到低排好，第 $k$ 贵的商品价格一定不会超过全店第 $k$ 贵的商品 $v_{k-1}$。如果直接购买全店**最贵的 $x$ 件**（下标 $0 \dots x-1$），那么每项价格都达到上界，其中最便宜的 $y$ 件（第 $x-y+1$ 贵到第 $x$ 贵）总价也必然同时达到最大值。

用数组 $\text{pre}[i]$ 预处理降序排列后前 $i$ 件商品的价格前缀和，那么每次询问的答案即为区间 $(x - y, x]$ 之和：

$$\text{ans} = \text{pre}[x] - \text{pre}[x - y]$$

## 易错点与细节

- **前缀和必须使用 64 位整数**：单价最大 $10^6$，商品数最多 $2 \times 10^5$，总和最高可达 $2 \times 10^{11}$，会直接超出 32 位 `int` 上限，务必用 `long long` 存储 `pre` 与 `ans`。
- **降序排序写法**：使用 `std::sort(v.rbegin(), v.rend())` 或 `std::ranges::sort(v, std::greater<>{})` 可直接按从大到小排序，避免下标倒着算出错。
- **询问相互独立**：商品库存不会被实际买走，共用同一套排序前缀和即可。

## 复杂度分析

- **时间复杂度**：排序需 $O(n \log n)$，前缀和为 $O(n)$，$q$ 次询问均为 $O(1)$，总时间复杂度为 $O(n \log n + q)$。
- **空间复杂度**：$O(n)$。

## 参考代码

```cpp
#include <bits/stdc++.h>

using i64 = long long;

void solve() {
    int n, q;
    std::cin >> n >> q;
    std::vector<int> v(n);
    for (auto &i : v) std::cin >> i;

    // 价格从大到小排序，并求前缀和
    std::sort(v.rbegin(), v.rend());
    std::vector<i64> pre(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        pre[i] = pre[i - 1] + v[i - 1];
    }

    while (q--) {
        int x, y;
        std::cin >> x >> y;

        // 买最贵的 x 件，最便宜的 y 件即第 (x - y + 1) .. x 件
        int l = x - y, r = x;
        i64 ans = pre[r] - pre[l];

        std::cout << ans << '\n';
    }
}

int main() {
    std::ios::sync_with_stdio(0);
    std::cin.tie(0);

    solve();
    return 0;
}
```
