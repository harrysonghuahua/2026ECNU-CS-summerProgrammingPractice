#include <bits/stdc++.h>
using namespace std;

// 判断字符串表示的十进制数是否为 0（忽略符号）
bool isZero(const string& s) {
    for (char c : s) if (c != '0') return false;
    return true;
}

// 去掉前导零
string stripLeadingZeros(string s) {
    size_t pos = s.find_first_not_of('0');
    if (pos == string::npos) return "0";
    return s.substr(pos);
}

// 比较绝对值大小（|a| > |b|）
bool absGreater(const string& a, const string& b) {
    string aa = stripLeadingZeros(a), bb = stripLeadingZeros(b);
    if (aa.size() != bb.size()) return aa.size() > bb.size();
    return aa > bb;
}

// 大整数加法（同号）
string addAbs(const string& a, const string& b) {
    string res;
    int i = a.size() - 1, j = b.size() - 1, carry = 0;
    while (i >= 0 || j >= 0 || carry) {
        int sum = carry;
        if (i >= 0) sum += a[i--] - '0';
        if (j >= 0) sum += b[j--] - '0';
        res.push_back('0' + sum % 10);
        carry = sum / 10;
    }
    reverse(res.begin(), res.end());
    return res;
}

// 大整数减法（|a| >= |b|，返回绝对值差）
string subAbs(const string& a, const string& b) {
    string res;
    int i = a.size() - 1, j = b.size() - 1, borrow = 0;
    while (i >= 0 || j >= 0) {
        int ai = (i >= 0) ? a[i--] - '0' : 0;
        int bj = (j >= 0) ? b[j--] - '0' : 0;
        int diff = ai - bj - borrow;
        if (diff < 0) { diff += 10; borrow = 1; }
        else borrow = 0;
        res.push_back('0' + diff);
    }
    reverse(res.begin(), res.end());
    return stripLeadingZeros(res);
}

// 大整数除以 2（只处理非负整数，向下取整）
string div2(const string& s) {
    string res;
    int rem = 0;
    for (char c : s) {
        int cur = rem * 10 + (c - '0');
        res.push_back('0' + cur / 2);
        rem = cur % 2;
    }
    return stripLeadingZeros(res);
}

// 大整数乘以 2
string mul2(const string& s) {
    string res;
    int carry = 0;
    for (int i = s.size() - 1; i >= 0; --i) {
        int cur = (s[i] - '0') * 2 + carry;
        res.push_back('0' + cur % 10);
        carry = cur / 10;
    }
    if (carry) res.push_back('0' + carry);
    reverse(res.begin(), res.end());
    return res;
}

// 大整数加 1（用于绝对值）
string addOne(const string& s) {
    string res = s;
    int i = res.size() - 1;
    while (i >= 0 && res[i] == '9') {
        res[i] = '0';
        --i;
    }
    if (i < 0) res = "1" + res;
    else res[i]++;
    return res;
}

// 判断字符串是否为奇数（只看最后一位）
bool isOdd(const string& s) {
    return (s.back() - '0') % 2 == 1;
}

// 计算 (n - r) / -2 ，其中 r ∈ {0,1} 且保证整除
// 返回新的 n（字符串，带符号）
string step(const string& n, int r, bool negative) {
    // 先计算 n - r
    string t;
    if (r == 0) t = n;
    else {
        // 从 n 中减 1（绝对值）
        if (negative) {
            // n 是负数，n - 1 的绝对值比原绝对值大 1
            t = addOne(n);
            // 符号不变
        } else {
            // 正数减 1，可能为 0
            if (n == "0") t = "0";
            else if (n == "1") t = "0";
            else {
                // 一般减法
                // 直接调用 subAbs(n, "1")，但这里 n 是正数
                t = subAbs(n, "1");
            }
        }
    }
    // 现在计算 t / -2，即先除以 2，再取相反数
    string half = div2(t);   // 非负整数除以 2
    // 符号反转
    if (negative) {
        // 原来负数，除以 -2 后变为正数（如果 half != "0"）
        return (half == "0") ? "0" : half;
    } else {
        // 原来正数，除以 -2 后变为负数
        return (half == "0") ? "0" : "-" + half;
    }
}

int main() {
    string input;
    cin >> input;
    if (input == "0") {
        cout << "0\n";
        return 0;
    }

    bool neg = (input[0] == '-');
    string num = (neg ? input.substr(1) : input);  // 绝对值

    string bits;
    while (!(num == "0" && !neg)) {  // 当前值不为 0
        // 判断当前数的奇偶性（考虑符号）
        int odd = isOdd(num) ? 1 : 0;
        bits.push_back('0' + odd);
        // 执行一步： n = (n - odd) / -2
        string newNum = step(num, odd, neg);
        // 解析新数
        if (newNum[0] == '-') {
            neg = true;
            num = newNum.substr(1);
        } else {
            neg = false;
            num = newNum;
        }
    }
    reverse(bits.begin(), bits.end());
    cout << bits << "\n";
    return 0;
}