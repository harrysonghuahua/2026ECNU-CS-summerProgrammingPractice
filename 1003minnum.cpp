#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <algorithm>
#include <cmath>
using namespace std;

// 将 __int128 转换为字符串（因 cout 不支持直接输出）
string int128_to_string(__int128 x) {
    if (x == 0) return "0";
    bool neg = false;
    if (x < 0) { neg = true; x = -x; }
    string s;
    while (x > 0) {
        int d = x % 10;
        s.push_back('0' + d);
        x /= 10;
    }
    if (neg) s.push_back('-');
    reverse(s.begin(), s.end());
    return s;
}

int main() {
    int T;
    cin >> T;
    for (int case_id = 0; case_id < T; case_id++) {
        string s;
        cin >> s;
        int n = s.length();

        // 统计不同字符个数和每个字符的权重（各出现位置权重之和）
        set<char> chars;
        for (char c : s) chars.insert(c);
        int cnt = chars.size();
        int B = max(2, cnt);  // 最小进制

        // 预计算 B 的幂（从 0 到 n-1）
        vector<__int128> powB(n);
        powB[0] = 1;
        for (int i = 1; i < n; i++) {
            powB[i] = powB[i - 1] * B;
        }

        // 计算每个字符的权重
        map<char, __int128> weight;
        for (int i = 0; i < n; i++) {
            char c = s[i];
            weight[c] += powB[n - 1 - i];  // 位置 i 的权重是 B^(n-1-i)
        }

        // 将不同字符排序：第一个字符必须排在最前（分配数码 1），其余按权重降序
        vector<char> distinct(chars.begin(), chars.end());
        char first = s[0];
        sort(distinct.begin(), distinct.end(), [&](char a, char b) {
            if (a == first) return true;   // a 是首位，排在前面
            if (b == first) return false;  // b 是首位，a 不能在其前
            return weight[a] > weight[b];  // 权重大的在前
        });

        // 分配数码
        map<char, int> digit;
        digit[first] = 1;   // 首位必须非零，分配最小非零数码 1
        int cur = 0;        // 从 0 开始分配
        for (char c : distinct) {
            if (c == first) continue;
            // 跳过已经被占用的数码 1
            while (cur == 1) cur++;
            digit[c] = cur;
            cur++;
        }

        // 计算结果
        __int128 result = 0;
        for (int i = 0; i < n; i++) {
            int d = digit[s[i]];
            result += (__int128)d * powB[n - 1 - i];
        }

        // 输出
        cout << "case #" << case_id << ":" << endl;
        cout << int128_to_string(result) << endl;
    }
    return 0;
}