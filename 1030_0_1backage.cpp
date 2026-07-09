#include <iostream>
#include <vector>
#include <algorithm>   // 使用 max 函数
using namespace std;

int main() {
    int T;          // 测试数据组数
    cin >> T;

    while (T--) {
        int n, M;   // n: 物品个数, M: 背包容量
        cin >> n >> M;

        vector<int> w(n), p(n);  // w[i] 重量, p[i] 价值
        for (int i = 0; i < n; ++i) {
            cin >> w[i] >> p[i];
        }

        // dp[j] 表示背包容量为 j 时能获得的最大价值
        // 初始化为 0，表示什么都不装价值为 0
        vector<int> dp(M + 1, 0);

        // 逐个考虑每个物品
        for (int i = 0; i < n; ++i) {
            // 逆序更新容量，保证每个物品只选一次（0-1 背包）
            // 从 M 递减到 w[i]，只有容量 >= 物品重量时才能转移
            for (int j = M; j >= w[i]; --j) {
                // 状态转移：不选当前物品 或 选当前物品
                dp[j] = max(dp[j], dp[j - w[i]] + p[i]);
            }
        }

        // 输出容量为 M 时的最大价值
        cout << dp[M] << endl;
    }

    return 0;
}