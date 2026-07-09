#include <iostream>
#include <vector>
using namespace std;

int main() {
    const int MAXN = 50;                // 题目给定的最大 n
    vector<long long> f(MAXN + 1, 0);   // f[i] 表示走到第 i 级台阶的走法数

    // 初始化前几个值
    f[0] = 1;
    f[1] = 1;
    f[2] = 2;
    f[3] = 4;

    // 递推计算所有可能的结果
    for (int i = 4; i <= MAXN; ++i) {
        f[i] = f[i-1] + f[i-2] + f[i-3] + f[i-4];
    }

    int T;
    cin >> T;                           // 读取测试用例数量

    for (int caseNo = 0; caseNo < T; ++caseNo) {
        int n;
        cin >> n;                       // 读取当前台阶数
        cout << "case #" << caseNo << ":" << endl;   // 输出编号
        cout << f[n] << endl;           // 输出走法总数
    }

    return 0;
}