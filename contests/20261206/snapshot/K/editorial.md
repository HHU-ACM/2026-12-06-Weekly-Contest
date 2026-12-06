## 思路分析

对于每次询问 $(l, r)$，需要统计满足 $l \le i < r$ 且 $s_i = s_{i+1}$ 的下标 $i$ 的个数。注意右端点 $r$ 本身作为下标时不参与比较（条件是严格小于 $r$）。

将“相邻两字符是否相等”转化为布尔数组 $e_i = [s_i = s_{i+1}]$（$1 \le i < n$），问题就变成了求数组 $e$ 在区间 $[l, r - 1]$ 内的元素之和。

除了常规的正向前缀和，也可以像参考代码中一样从后往前维护**后缀和**数组 $\text{pre}[i]$：令 $\text{pre}[i]$ 表示在后缀 $s[i \dots n]$ 中满足 $s_j = s_{j+1}$ 的个数（$1$-indexed），递推关系为：

$$\text{pre}[i] = \text{pre}[i + 1] + [s_i = s_{i+1}]$$

由于询问需要的是起点在 $[l, r - 1]$ 的相邻对数，恰好等于起点 $\ge l$ 的总数减去起点 $\ge r$ 的总数，因此答案直接为：

$$\text{ans} = \text{pre}[l] - \text{pre}[r]$$

## 易错点与细节

- **下标与开闭区间**：题目下标从 $1$ 开始，而 C++ 字符串 `s` 下标从 $0$ 开始。注意参考代码在从后往前填表时把 `s[i] == s[i+1]`（$0$-indexed）对应到了 $1$-indexed 的 `pre[i+1]`，因此查询直接用 `pre[l] - pre[r]` 刚好抵消偏移。
- **关闭同步流**：$m \le 10^5$ 组查询与输出，务必开启 `sync_with_stdio(0); cin.tie(0);` 并用 `'\n'` 换行。

## 复杂度分析

- **时间复杂度**：预处理后缀和 $O(n)$，每次查询 $O(1)$，总时间复杂度为 $O(n + m)$。
- **空间复杂度**：$O(n)$。

## 参考代码

```cpp
#include <bits/stdc++.h>

void solve() {
    int q;
    std::string s;

    std::cin >> s;
    std::cin >> q;
    int len = s.size();
    // pre[i] (1-indexed) 记录下标 >= i 的位置中 s[j] == s[j+1] 的总数
    std::vector<int> pre(len + 1, 0);

    for (int i = len - 2; i >= 0; --i) {
        if (s[i] == s[i + 1]) {
            pre[i + 1] = pre[i + 2] + 1;
        } else {
            pre[i + 1] = pre[i + 2];
        }
    }

    while (q--) {
        int l, r;
        std::cin >> l >> r;

        // 区间 [l, r - 1] 内的相邻相等对数即为后缀差
        int ans = pre[l] - pre[r];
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
