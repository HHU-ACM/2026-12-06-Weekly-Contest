## 思路分析

高桥君必须按从第 $1$ 只到第 $N$ 只的固定顺序遭遇怪物，且最终要击败第 $N$ 只怪物，这要求在面对第 $N$ 只怪物时，他的等级至少达到 $\text{target} = L_N$。

首先我们做一个**可达性剪枝**与预筛选：从前往后扫描一遍怪物，维护“若能打则必打”所能到达的最大可能等级 `level`（初始为 $1$）。凡是遇到 $L_i \le \text{level}$ 的怪物，才存在被击败的可能，将其加入候选列表 `power` 并令 `level++`；若 $L_i > \text{level}$，无论之前怎么打都不可能到达足够的等级，直接跳过。

若整轮扫描后仍有 `level <= target`（注意 `level` 已统计到第 $N$ 只之后的理论上限，严格来说前 $N - 1$ 只最多把等级推到 `level - 1`，这里只需判断按此顺推后最终 `level <= target` 还是在选第 $N$ 只之前能否够到 $L_N$：实际上若前 $N-1$ 只推不出至少 $L_N$ 级，第 $N$ 只也不会被选进 `power`，故 `level` 始终 $\le L_N$），就说明**必然无法击败第 $N$ 只怪物**，直接输出 `-1`。

否则问题转化为带前置条件约束的 **0/1 背包 DP**：
设 $dp_j$ 表示处理完若干只候选怪物后，恰好达到等级 $j$ 的最小体力消耗。初始 $dp_1 = 0$，其余状态设为无穷大 `INF = 1e18`。
对于每只候选怪物 $(L, P)$，它能用于将等级从 $j - 1$ 提升到 $j$，当且仅当战斗前等级 $j - 1 \ge L$。按等级 $j$ 从高到低倒序转移（防止同一只怪物被重复使用）：

$$dp_j = \min(dp_j,\, dp_{j-1} + P) \quad (j - 1 \ge L)$$

注意：第 $N$ 只怪物即便进了 `power`，因为它的等级要求就是 $\text{target}$，在 $j \le \text{target}$ 时永远不满足 $j - 1 \ge \text{target}$，因此 DP 循环绝不会把它提前消费掉。循环结束后直接输出 `dp[target] + v[n - 1].pow` 即可。

## 易错点与细节

- **无穷大与 64 位整数**：最多有 $6000$ 只怪物、每只消耗高达 $10^9$，总体力可达 $6 \times 10^{12}$，不仅必须用 `long long`（`i64`），`dp` 数组的无穷大初值也必须严格大于 $6 \times 10^{12}$（如 `1e18`）。
- **倒序转移避免同物品复用**：就像标准 0/1 背包一样，第二维 $j$ 必须从 `target` 倒序枚举至 `power[i].lev + 1`，否则同一只怪物会在同一层内被多次击败升级。
- **边界 $L_N = 1$**：若第 $N$ 只怪物等级就是 $1$，则无需击败前面任何怪物，`dp[1] = 0`，直接输出 $P_N$，上述代码自然兼容。

## 复杂度分析

- **时间复杂度**：若能通过可达性检验，必有 $L_N \le N$，外层循环与内层等级枚举均不超过 $N$，最坏时间复杂度为 $O(N^2)$。
- **空间复杂度**：$O(N)$。

## 参考代码

```cpp
#include <bits/stdc++.h>

using i64 = long long;
const i64 INF = 1e18;

struct mon {
    i64 lev;
    i64 pow;
};

void solve() {
    int n;
    std::cin >> n;

    std::vector<mon> v(n);
    for (int i = 0; i < n; ++i) std::cin >> v[i].lev >> v[i].pow;

    int level = 1;
    int target = v[n - 1].lev;
    std::vector<mon> power;

    // 顺次筛选出可能达到战斗前置等级的怪物
    for (int i = 0; i < n; ++i) {
        if (v[i].lev <= level) {
            level++;
            power.push_back(v[i]);
        }
    }

    if (level <= target) {
        std::cout << -1 << '\n';
        return;
    }

    std::vector<i64> dp(target + 1, INF);
    dp[1] = 0;

    // 倒序做 0/1 背包：只有当前等级 j-1 >= L 时才能通过该怪物升到 j 级
    for (int i = 0; i < (int)power.size(); ++i) {
        for (int j = target; j - 1 >= power[i].lev; --j) {
            dp[j] = std::min(dp[j], dp[j - 1] + power[i].pow);
        }
    }

    std::cout << dp[target] + v[n - 1].pow << '\n';
}

int main() {
    std::ios::sync_with_stdio(0);
    std::cin.tie(0);

    solve();
    return 0;
}
```
