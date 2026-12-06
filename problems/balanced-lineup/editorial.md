## 思路分析

本题没有修改操作，只询问静态序列 $[A, B]$ 内的“最大值与最小值之差”，是一道经典的静态区间最值查询（**RMQ**）问题。虽然线段树也能在 $O((N + Q)\log N)$ 内通过，但对于 $Q \le 200000$ 的海量查询，使用 **ST 表（Sparse Table）** 可以做到**单次查询 $O(1)$**，实现简洁且运行飞快。

### 1. 预处理倍增极值表
分别维护最大值表 $\text{mx}[k][i]$ 与最小值表 $\text{mn}[k][i]$，表示从下标 $i$ 开始、长度为 $2^k$ 的闭区间 $[i, i + 2^k - 1]$ 内的最大值与最小值（$1 \le i \le N$）。
- **初值**：当 $k = 0$ 时，区间长度为 $1$，$\text{mx}[0][i] = \text{mn}[0][i] = h_i$。
- **倍增合并**：将长度为 $2^k$ 的区间从正中间拆为左半部分 $[i, i + 2^{k-1} - 1]$ 与右半部分 $[i + 2^{k-1}, i + 2^k - 1]$，即可由第 $k - 1$ 层直接转移：

$$\text{mx}[k][i] = \max\bigl(\text{mx}[k - 1][i],\, \text{mx}[k - 1][i + 2^{k-1}]\bigr)$$
$$\text{mn}[k][i] = \min\bigl(\text{mn}[k - 1][i],\, \text{mn}[k - 1][i + 2^{k-1}]\bigr)$$

同时线性预处理出每个区间长度对应的最大 $2$ 的幂次 $\text{lg}[\text{len}] = \lfloor \log_2(\text{len}) \rfloor$，避免查询时反复调用浮点对数函数。

### 2. $O(1)$ 回答查询
对于查询区间 $[l, r]$（即题中的 $[A, B]$），设其长度为 $\text{len} = r - l + 1$，取 $k = \text{lg}[\text{len}]$。
由定义有 $2^k \le \text{len} < 2^{k+1}$，因此：
- 从左端点向右延伸长度为 $2^k$ 的区间 $[l,\, l + 2^k - 1]$；
- 从右端点向左延伸长度为 $2^k$ 的区间 $[r - 2^k + 1,\, r]$。

这两个区间中间虽然可能重叠，但并集**恰好完全覆盖** $[l, r]$ 而不越界！由于 $\max$ 与 $\min$ 均满足**可重复贡献性**（元素被统计多次不会改变极值），直接把两段极值合并即可得出答案 $\max - \min$。

## 易错点与细节

- **禁止询问时实时计算 `std::log2`**：$Q = 2 \times 10^5$ 时，预先用 `lg[i] = lg[i >> 1] + 1` 递推对数表既无浮点精度误差，又能保证严格 $O(1)$ 查询。
- **空间与层数**：$N \le 50000 < 2^{16}$，令外层倍增维度为 `LOG + 1`（其中 `LOG = lg[n] \le 15`），内层下标用 `1 .. n` 对应题面 $1$-indexed 的查询区间，不易写错偏移量。
- **右块起点公式**：从 $r$ 倒推长度为 $2^k$ 的区间起点为 `r - (1 << k) + 1`，切勿忘记 `+ 1`。

## 复杂度分析

- **时间复杂度**：预处理对数表与两张 ST 表耗时 $O(N \log N)$，每次查询 $O(1)$，总时间复杂度为 $O(N \log N + Q)$。
- **空间复杂度**：$O(N \log N)$（约占 $6\text{ MB}$ 内存，远小于限制）。

## 参考代码

```cpp
#include <bits/stdc++.h>

void solve() {
    int n, q;
    std::cin >> n >> q;

    // 线性预处理 log2(1..n)，避免查询时反复调用浮点 log2
    std::vector<int> lg(n + 1, 0);
    for (int i = 2; i <= n; ++i) lg[i] = lg[i >> 1] + 1;

    int LOG = lg[n];
    std::vector<std::vector<int>> mx(LOG + 1, std::vector<int>(n + 1));
    std::vector<std::vector<int>> mn(LOG + 1, std::vector<int>(n + 1));

    for (int i = 1; i <= n; ++i) {
        std::cin >> mx[0][i];
        mn[0][i] = mx[0][i];
    }

    // 倍增合并区间极值
    for (int k = 1; k <= LOG; ++k) {
        int half = 1 << (k - 1);
        for (int i = 1; i + (1 << k) - 1 <= n; ++i) {
            mx[k][i] = std::max(mx[k - 1][i], mx[k - 1][i + half]);
            mn[k][i] = std::min(mn[k - 1][i], mn[k - 1][i + half]);
        }
    }

    while (q--) {
        int l, r;
        std::cin >> l >> r;
        int k = lg[r - l + 1];
        // 左右两段长度为 2^k 的区间并集恰好覆盖 [l, r]
        int hi = std::max(mx[k][l], mx[k][r - (1 << k) + 1]);
        int lo = std::min(mn[k][l], mn[k][r - (1 << k) + 1]);
        std::cout << hi - lo << '\n';
    }
}

int main() {
    std::ios::sync_with_stdio(0);
    std::cin.tie(0);

    solve();
    return 0;
}
```
