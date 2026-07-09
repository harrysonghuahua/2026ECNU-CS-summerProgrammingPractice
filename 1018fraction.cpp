#include <iostream>
#include <string>
using namespace std;

// 辗转相除法求最大公约数
long long gcd(long long a, long long b) {
    return b == 0 ? a : gcd(b, a % b);
}

int main() {
    int n;
    cin >> n;                     // 读入分数个数

    long long sum_num = 0, sum_den = 1;   // 当前总和 = 0/1

    for (int i = 0; i < n; ++i) {
        string s;
        cin >> s;                 // 读入一个分数，如 "1/3"

        // 解析分子 a 和分母 b
        size_t pos = s.find('/');
        long long a = stoll(s.substr(0, pos));
        long long b = stoll(s.substr(pos + 1));

        // 通分：计算 sum_den 和 b 的最小公倍数
        long long lcm = sum_den / gcd(sum_den, b) * b;

        // 分子通分后相加
        sum_num = sum_num * (lcm / sum_den) + a * (lcm / b);
        sum_den = lcm;

        // 约分
        long long g = gcd(sum_num, sum_den);
        sum_num /= g;
        sum_den /= g;
    }

    // 输出最简分数
    cout << sum_num << "/" << sum_den << endl;
    return 0;
}