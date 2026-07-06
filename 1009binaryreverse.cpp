#include <iostream>
#include <string>
#include <algorithm>
using namespace std;
// 十进制字符串 s 除以 2，返回商，同时通过引用返回余数 (0 或 1)
string div2(const string& s, int& rem) {
    string q;
    int cur = 0;
    for (char ch : s) {
        cur = cur * 10 + (ch - '0');   // 当前被除数
        q.push_back(cur / 2 + '0');    // 商位
        cur %= 2;                      // 余数留给下一位
    }
    rem = cur; // 最后的余数
    // 去掉前导零
    size_t pos = q.find_first_not_of('0');
    if (pos == string::npos) return "0";
    return q.substr(pos);
}
// 十进制字符串转二进制字符串（无前导零）
string decToBin(string dec) {
    if (dec == "0") return "0";
    string bin;
    while (dec != "0") {
        int rem;
        dec = div2(dec, rem);
        bin.push_back(rem ? '1' : '0');
    }
    reverse(bin.begin(), bin.end()); // 余数是从低位到高位，反转得到正常顺序
    return bin;
}
// 二进制字符串转十进制字符串（大数累乘2加bit）
string binToDec(const string& bin) {
    string res = "0";
    for (char bit : bin) {
        // res = res * 2 + (bit - '0')
        // 先乘以2
        string mul;
        int carry = 0;
        for (int i = (int)res.size() - 1; i >= 0; --i) {
            int digit = (res[i] - '0') * 2 + carry;
            mul.push_back(digit % 10 + '0');
            carry = digit / 10;
        }
        if (carry) mul.push_back(carry + '0');
        reverse(mul.begin(), mul.end());
        // 加上当前位
        int add = bit - '0';
        int i = mul.size() - 1, j = 0; // 实际只加一位，但为统一用大数加法
        // 这里直接加在最低位，因为只加0或1，且是加到个位
        string sum;
        int carry2 = add;
        int idx = mul.size() - 1;
        while (idx >= 0 || carry2) {
            int s = carry2;
            if (idx >= 0) s += mul[idx] - '0';
            sum.push_back(s % 10 + '0');
            carry2 = s / 10;
            --idx;
        }
        reverse(sum.begin(), sum.end());
        res = sum;
    }
    return res;
}
int main() {
    int T;
    cin >> T;
    for (int caseNo = 0; caseNo < T; ++caseNo) {
        string n;
        cin >> n;
        string bin = decToBin(n);
        reverse(bin.begin(), bin.end());  // 倒置
        string ans = binToDec(bin);
        cout << "case #" << caseNo << ":" << endl;
        cout << ans << endl;
    }
    return 0;
}