#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

// 求最大公约数
long long gcd(long long a, long long b) {
    while (b) {
        long long t = a % b;
        a = b;
        b = t;
    }
    return a;
}

int main() {
    string s;
    cin >> s;

    // 分离整数部分和小数部分
    size_t dot = s.find('.');
    string intPart = s.substr(0, dot);
    string fracPart = (dot == string::npos) ? "" : s.substr(dot + 1);

    // 计算整数部分（按平衡三进制）
    long long intVal = 0;
    long long weight = 1;
    for (int i = (int)intPart.size() - 1; i >= 0; --i) {
        char ch = intPart[i];
        int digit;
        if (ch == '0') digit = 0;
        else if (ch == '1') digit = 1;
        else if (ch == '2') digit = -1;
        else continue;   // 不会出现
        intVal += digit * weight;
        weight *= 3;
    }

    // 计算小数部分（化为以 3^len 为分母的分数）
    long long fracNum = 0;
    long long fracDen = 1;
    if (!fracPart.empty()) {
        int len = (int)fracPart.size();
        for (int i = 0; i < len; ++i) {
            char ch = fracPart[i];
            int digit;
            if (ch == '0') digit = 0;
            else if (ch == '1') digit = 1;
            else if (ch == '2') digit = -1;
            else continue;
            fracNum = fracNum * 3 + digit;
        }
        // 计算 3^len
        fracDen = 1;
        for (int i = 0; i < len; ++i) fracDen *= 3;
    }

    // 合并为总分数：总分子 = 整数部分 * 分母 + 小数部分分子
    long long totalNum = intVal * fracDen + fracNum;
    long long totalDen = fracDen;

    // 处理 totalNum == 0 的情况
    if (totalNum == 0) {
        cout << 0 << endl;
        return 0;
    }

    // 约分
    long long g = gcd(llabs(totalNum), totalDen);
    totalNum /= g;
    totalDen /= g;

    // 转换为带分数
    // 符号单独处理，取绝对值
    long long sign = (totalNum < 0) ? -1 : 1;
    long long absNum = (totalNum > 0) ? totalNum : -totalNum;
    long long intPartResult = absNum / totalDen;
    long long rem = absNum % totalDen;

    // 输出
    if (rem == 0) {
        // 只有整数部分
        cout << sign * intPartResult << endl;
    } else {
        if (intPartResult != 0) {
            // A B/C 格式
            cout << sign * intPartResult << " " << rem << " " << totalDen << endl;
        } else {
            // 只有分数 B/C，需要处理符号
            if (sign == -1) cout << "-";
            cout << rem << " " << totalDen << endl;
        }
    }

    return 0;
}