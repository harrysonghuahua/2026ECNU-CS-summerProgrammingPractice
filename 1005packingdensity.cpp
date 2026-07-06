#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

// 统计一个字节中 1 的个数
int countOnes(unsigned char c) {
    int cnt = 0;
    while (c) {
        cnt += (c & 1);
        c >>= 1;
    }
    return cnt;
}

// 欧几里得算法求最大公约数
int gcd(int a, int b) {
    return b ? gcd(b, a % b) : a;
}

int main() {
    int n;
    cin >> n;
    string line;
    getline(cin, line);   // 吃掉第一行末尾的换行符

    for (int i = 0; i < n; ++i) {
        getline(cin, line);                // 读取整行（保留空格、制表符等）
        int totalBytes = line.size();
        int totalBits = totalBytes * 8;
        int ones = 0;

        for (char ch : line) {
            unsigned char uc = static_cast<unsigned char>(ch);
            ones += countOnes(uc);
        }

        int g = gcd(ones, totalBits);
        cout << ones / g << "/" << totalBits / g << endl;
    }

    return 0;
}