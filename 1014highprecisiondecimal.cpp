#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

// 去除前导零，保留至少一个 '0'
string trimLeadingZeros(string s) {
    size_t pos = s.find_first_not_of('0');
    if (pos == string::npos) return "0";
    return s.substr(pos);
}

// 大整数加法（返回字符串）
string addBig(const string& a, const string& b) {
    string res;
    int carry = 0;
    int i = a.size() - 1, j = b.size() - 1;
    while (i >= 0 || j >= 0 || carry) {
        int sum = carry;
        if (i >= 0) sum += a[i--] - '0';
        if (j >= 0) sum += b[j--] - '0';
        res.push_back((sum % 10) + '0');
        carry = sum / 10;
    }
    reverse(res.begin(), res.end());
    return res;
}

// 对结果 res_str（表示 A*10^K）四舍五入到 N 位小数，返回格式化字符串
string roundAndFormat(const string& res_str, int K, int N) {
    // 保证至少有 K+1 位（至少一位整数）
    string padded = res_str;
    if ((int)padded.size() < K + 1) {
        padded = string(K + 1 - padded.size(), '0') + padded;
    }

    string intPart = padded.substr(0, padded.size() - K);     // 整数部分
    string fracPart = padded.substr(padded.size() - K);       // 小数部分（长度 K）

    // 取前 N 位小数
    string fracN = fracPart.substr(0, N);

    // 四舍五入：看第 N 位（索引 N）是否 >= 5
    if (K > N && fracPart[N] >= '5') {
        string one = "1";
        string newFrac = addBig(fracN, one);
        if (newFrac.size() > N) {
            // 进位到整数部分
            intPart = addBig(intPart, "1");
            fracN = string(N, '0');
        } else {
            // 补前导零到 N 位
            fracN = string(N - newFrac.size(), '0') + newFrac;
        }
    }

    intPart = trimLeadingZeros(intPart);
    return intPart + "." + fracN;
}

int main() {
    string A, B, sN;
    cin >> A >> B >> sN;
    int N = stoi(sN);

    // 解析 A
    size_t dotA = A.find('.');
    string intA, fracA;
    if (dotA == string::npos) {
        intA = A;
        fracA = "";
    } else {
        intA = A.substr(0, dotA);
        fracA = A.substr(dotA + 1);
        if (intA.empty()) intA = "0";
    }
    intA = trimLeadingZeros(intA);

    // 解析 B
    size_t dotB = B.find('.');
    string intB, fracB;
    if (dotB == string::npos) {
        intB = B;
        fracB = "";
    } else {
        intB = B.substr(0, dotB);
        fracB = B.substr(dotB + 1);
        if (intB.empty()) intB = "0";
    }
    intB = trimLeadingZeros(intB);

    // 统一小数位数 K（至少 N+1，保证有第 N+1 位用于四舍五入）
    int K = max({ (int)fracA.size(), (int)fracB.size(), N + 1 });

    // 小数部分右侧补零到 K 位
    string fracA_pad = fracA + string(K - fracA.size(), '0');
    string fracB_pad = fracB + string(K - fracB.size(), '0');

    // 拼接为整数表示（相当于放大 10^K 倍）
    string bigA = intA + fracA_pad;
    string bigB = intB + fracB_pad;

    // 加法
    string res = addBig(bigA, bigB);

    // 四舍五入并输出
    cout << roundAndFormat(res, K, N) << endl;

    return 0;
}