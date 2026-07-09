#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

int n;
vector<int> weights;
vector<bool> canMeasure;  // canMeasure[W] = true 表示重量 W 可以被称出
int totalSum;

// 深度优先搜索，枚举每个砝码的三种状态
// idx: 当前处理到第几个砝码 (0 ~ n-1)
// curSum: 当前天平两边的差值（物体对侧 - 物体同侧）
void dfs(int idx, int curSum) {
    if (idx == n) {
        // 枚举结束，如果当前总重量为正数，则标记为可称出
        if (curSum > 0) {
            canMeasure[curSum] = true;
        }
        return;
    }

    // 状态1：不放当前砝码
    dfs(idx + 1, curSum);

    // 状态2：把当前砝码放在物体对侧（加重量）
    dfs(idx + 1, curSum + weights[idx]);

    // 状态3：把当前砝码放在物体同侧（减重量，相当于抵消）
    dfs(idx + 1, curSum - weights[idx]);
}

int main() {
    cin >> n;
    weights.resize(n);
    totalSum = 0;
    for (int i = 0; i < n; i++) {
        cin >> weights[i];
        totalSum += weights[i];
    }

    // 初始化标记数组，下标从 0 到 totalSum
    canMeasure.assign(totalSum + 1, false);

    // 从第 0 个砝码开始，初始差值为 0
    dfs(0, 0);

    // 构造输出字符串
    string ans = "";
    for (int w = 1; w <= totalSum; w++) {
        ans += (canMeasure[w] ? '1' : '0');
    }

    cout << ans << endl;
    return 0;
}