#include <bits/stdc++.h>
using namespace std;

int main() {
    int i;
    cin >> i;                 // 读入 i (0 ≤ i ≤ 15)

    string s = "0";           // s0 = "0"

    for (int step = 0; step < i; step++) {
        string anti = s;      // 复制当前字符串
        for (char &c : anti) {
            c = (c == '0' ? '1' : '0');   // 每一位取反
        }
        s += anti;            // 连接
    }

    cout << s << endl;        // 输出结果
    return 0;
}