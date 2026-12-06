## 思路分析

各次查询相互独立，不会永久改变原数组 $a$。

先预处理原数组的前缀和数组 $\text{pre}$，其中 $\text{pre}[0] = 0$，$\text{pre}[i] = \sum_{j=1}^i a_j$，因此原数组总和为 $\text{pre}[n]$。

对于单次询问 $(l, r, k)$，若把闭区间 $[l, r]$ 全部替换为 $k$：
- 被覆盖掉的旧区间元素之和为 $\text{changing} = \text{pre}[r] - \text{pre}[l - 1]$；
- 填入的新区间长度为 $r - l + 1$，元素之和为 $(r - l + 1) \cdot k$。

由此直接算出替换后整个数组的新总和：

$$\text{sum} = \text{pre}[n] - (\text{pre}[r] - \text{pre}[l - 1]) + (r - l + 1) \cdot k$$

只需判断 $\text{sum}$ 是否为奇数即可（奇数为 `YES`，偶数为 `NO`）。

## 易错点与细节

- **乘法溢出隐雷（重要）**：当 $k = 10^9$ 且区间长度 $r - l + 1 = 2 \times 10^5$ 时，乘积高达 $2 \times 10^{14}$！如果直接写 `k * (r - l + 1)` 且三者都是 `int`，会在相乘阶段发生 **32 位有符号整数溢出**（未定义行为，甚至可能导致符号错误）。题解参考代码已补上 `1LL * k * (r - l + 1)` 规避此坑。
- **使用前缀和而不是暴力修改**：每组有 $q \le 2 \times 10^5$ 次查询，每次必须 $O(1)$ 计算新和，不能暴力遍历区间 $[l, r]$。

## 复杂度分析

- **时间复杂度**：每组预处理 $O(n)$、单次查询 $O(1)$，总时间复杂度为 $O(\sum(n + q))$。
- **空间复杂度**：$O(n)$。

## 参考代码

```cpp
#include <bits/stdc++.h>

using i64 = long long;

void solve() {
    int n, q;
    std::cin >> n >> q;

    std::vector<int> v(n);
    std::vector<i64> pre(n + 1, 0);

    for (int i = 0; i < n; ++i) {
        std::cin >> v[i];
        pre[i + 1] = pre[i] + v[i];
    }

    while (q--) {
        i64 sum = pre[n];
        int l, r, k;
        std::cin >> l >> r >> k;

        i64 changing = pre[r] - pre[l - 1];
        // 务必乘 1LL 转为 64 位整数，防止 k * (r - l + 1) 在 int 内溢出
        sum = sum - changing + 1LL * k * (r - l + 1);

        std::cout << (sum % 2 ? "YES" : "NO") << '\n';
    }
}

int main() {
    std::ios::sync_with_stdio(0);
    std::cin.tie(0);

    int t;
    std::cin >> t;

    while (t--) solve();
    return 0;
}
```
