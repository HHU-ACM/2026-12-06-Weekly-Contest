## 思路分析

询问“值在闭区间 $[l, r]$ 内的元素数量”与数组原先的排列顺序无关，因此先对数组 $a$ 从小到大排序。

在有序数组中，所有满足 $l \le a_i \le r$ 的元素必然集中构成一段连续区间。对每次询问 $(l, r)$ 进行两次二分：
1. `it_l = std::ranges::lower_bound(v, l)`：定位**第一个不小于 $l$（即 $\ge l$）** 的元素位置；
2. `it_r = std::ranges::upper_bound(v, r)`：定位**第一个严格大于 $r$（即 $> r$）** 的元素位置。

于是满足 $l \le a_i \le r$ 的元素恰好位于左闭右开区间 $[\text{it\_l}, \text{it\_r})$ 中，其个数直接为 `it_r - it_l`。若显式转化为左右闭区间下标 `ll` 与 `rr`（当 `it_l != v.end()` 时 `ll = it_l - v.begin()`、`rr = it_r - v.begin() - 1`），则答案为 `rr - ll + 1`。

## 易错点与细节

- **左右边界均无满足元素时的处理**：若数组中所有元素都小于 $l$，则 `it_l == v.end()`，直接输出 `0`；若所有元素都在区间之外但存在 $\ge l$ 且 $> r$ 的元素，则 `it_l == it_r`，此时 `rr = ll - 1`，`rr - ll + 1` 恰好也为 `0`。
- **最简写法**：一旦排序完成，`std::ranges::upper_bound(v, r) - std::ranges::lower_bound(v, l)` 在 $l \le r$ 时恒为非负整数，可直接作为答案输出。
- **快读不能漏**：$n, k \le 10^5$ 且共有 $k$ 行询问输出，必须关闭同步流并使用 `'\n'`。

## 复杂度分析

- **时间复杂度**：排序耗时 $O(n \log n)$，$k$ 次二分查询耗时 $O(k \log n)$，总时间复杂度为 $O((n + k)\log n)$。
- **空间复杂度**：$O(n)$。

## 参考代码

```cpp
#include <bits/stdc++.h>

using i64 = long long;

void solve() {
    int n;
    std::cin >> n;
    std::vector<i64> v(n);
    for (auto &i : v) std::cin >> i;
    int k;
    std::cin >> k;

    std::ranges::sort(v);

    while (k--) {
        i64 l, r;
        std::cin >> l >> r;
        i64 ans = 0;

        // 定位 >= l 的首位置与 > r 的首位置
        auto it_l = std::ranges::lower_bound(v, l);
        auto it_r = std::ranges::upper_bound(v, r);

        if (it_l != v.end()) {
            i64 ll = it_l - v.begin();
            i64 rr = (it_r != v.end() ? it_r - v.begin() - 1 : n - 1);
            ans = rr - ll + 1;
        }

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
