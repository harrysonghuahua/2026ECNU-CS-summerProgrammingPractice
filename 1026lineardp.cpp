#include <bits/stdc++.h>
using namespace std;

int main() {
    int W1, W2;
    string s;
    for (int t = 0; t < 4; ++t) {
        cin >> W1 >> W2 >> s;
        int n = s.size();
        const int INF = 1e9;
        // dp[i][c] 表示处理完前 i 个字符，且第 i-1 个字符为 c 的最小权值
        vector<vector<int>> dp(n + 1, vector<int>(2, INF));
        // 处理第一个字符行B
        if (s[0] == '0' || s[0] == '?') dp[1][0] = 0;
        if (s[0] == '1' || s[0] == '?') dp[1][1] = 0;
        //行C
        for (int i = 1; i < n; ++i) {
            for (int prev = 0; prev <= 1; ++prev) {
                if (dp[i][prev] == INF) continue;//行D
                // 枚举当前字符
                for (int cur = 0; cur <= 1; ++cur) {//行E
                    if (s[i] != '?' && s[i] != (cur + '0')) continue; // 字符不匹配
                    int add = 0;
                //行 F
                    if (prev == 0 && cur == 1) add = W1;
                    else if (prev == 1 && cur == 0) add = W2;
                    //行G
                    dp[i + 1][cur] = min(dp[i + 1][cur], dp[i][prev] + add);
                }
            }
        }
        cout << min(dp[n][0], dp[n][1]) << '\n';
    }
    return 0;
}