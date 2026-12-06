## 思路分析

本题要求在**非降序**数组 $a_1, a_2, \dots, a_n$ 中，对每次查询 $x$ 找出满足 $a_i \le x$ 的最大下标 $i$（若不存在则输出 `0`）。

利用数组的单调有序性，我们使用标准库二分函数 `std::upper_bound` 查找**第一个严格大于 $x$** 的元素迭代器 `it`。由于它之前的每个元素都满足 $a_i \le x$，它后面的每个元素都严格大于 $x$，所以它到数组起始位置 `v1.begin()` 的距离：

$$\text{ans} = \text{it} - \text{v1.begin()}$$

恰好就是所有不超过 $x$ 的元素个数，也即题目要求的 $1$-indexed 最大下标。

这一公式自然涵盖了全部边界情形：
- 若所有元素都严格大于 $x$，`it` 指向 `v1.begin()`，结果为 $0$；
- 若所有元素都不超过 $x$，`it` 指向 `v1.end()`，结果为 $n$；
- 若有多个元素等于 $x$，`upper_bound` 会越过所有等于 $x$ 的位置，准确返回最后一个 $x$ 的 $1$-indexed 下标。

## 易错点与细节

- **区分 `lower_bound` 与 `upper_bound`**：查找“$\le x$ 的最右位置”应使用 `upper_bound`（第一个 $> x$ 的位置，即把所有等于 $x$ 的元素都包含在左侧）；若误用 `lower_bound` 则会漏掉等于 $x$ 的元素。
- **无序与有序**：题目输入已保证数组按非降序排列，直接二分即可，实际可省去额外的 `sort` 排序。
- **I/O 加速**：$n, k \le 10^5$ 时建议开启 `sync_with_stdio(0); cin.tie(0);` 并用 `'\n'` 换行。

## 复杂度分析

- **时间复杂度**：若省去冗余排序，建表 $O(n)$、单次二分 $O(\log n)$，总时间复杂度为 $O(n + k\log n)$；若保留排序则为 $O((n + k)\log n)$，均轻松通过。
- **空间复杂度**：$O(n + k)$（若边读查询边输出可将查询存储降至 $O(1)$）。

## 参考代码

```cpp
#include <bits/stdc++.h>

void solve() {
    int n, k;
    std::cin >> n >> k;
    std::vector<int> v1(n), v2(k);
    for (auto &i : v1) std::cin >> i;
    for (auto &i : v2) std::cin >> i;

    // 题目已保证非降序，排序为兜底写法，可省略
    std::ranges::sort(v1);

    for (int i = 0; i < k; ++i) {
        // 第一个 > v2[i] 的下标(0-based)，即 <= v2[i] 的最大 1-based 下标
        int ans = std::upper_bound(v1.begin(), v1.end(), v2[i]) - v1.begin();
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
