#include <bits/stdc++.h>
using namespace std;

// 去除前导零，空串或全零返回 "0"
string trim_leading_zeros(string s) {
    if (s.empty()) return "0";
    size_t pos = s.find_first_not_of('0');
    if (pos == string::npos) return "0";
    return s.substr(pos);
}

// 解析浮点数串，分离整数部分和小数部分
void parse_number(const string& s, string& intPart, string& decPart) {
    size_t dot = s.find('.');
    if (dot == string::npos) {
        intPart = s;
        decPart = "";
    } else {
        intPart = s.substr(0, dot);
        decPart = s.substr(dot + 1);
    }
    intPart = trim_leading_zeros(intPart);
}

// 比较两个数的大小，返回 1 (a>b), -1 (a<b), 0 (a==b)
int compare_numbers(const string& intA, const string& decA,
                    const string& intB, const string& decB) {
    if (intA.size() != intB.size())
        return intA.size() > intB.size() ? 1 : -1;
    if (intA != intB)
        return intA > intB ? 1 : -1;

    int len = max(decA.size(), decB.size());
    string decA_pad = decA + string(len - decA.size(), '0');
    string decB_pad = decB + string(len - decB.size(), '0');
    if (decA_pad != decB_pad)
        return decA_pad > decB_pad ? 1 : -1;
    return 0;
}

// 固定长度的大整数减法，a, b 长度相同，保证 a >= b
string subtract_fixed(const string& a, const string& b) {
    int len = a.size();
    string res(len, '0');
    int borrow = 0;
    for (int i = len - 1; i >= 0; --i) {
        int ai = a[i] - '0';
        int bi = b[i] - '0' + borrow;
        if (ai >= bi) {
            res[i] = (ai - bi) + '0';
            borrow = 0;
        } else {
            res[i] = (ai + 10 - bi) + '0';
            borrow = 1;
        }
    }
    return res;
}

// 字符串表示的大整数加 1
string add_one(string s) {
    int carry = 1;
    for (int i = (int)s.size() - 1; i >= 0; --i) {
        if (s[i] == '9') {
            s[i] = '0';
            carry = 1;
        } else {
            s[i] = (s[i] - '0' + 1) + '0';
            carry = 0;
            break;
        }
    }
    if (carry) s = "1" + s;
    return s;
}

int main() {
    string line;
    getline(cin, line);
    istringstream iss(line);
    string A, B;
    int N;
    if (!(iss >> A >> B >> N)) return 0;

    string intA, decA, intB, decB;
    parse_number(A, intA, decA);
    parse_number(B, intB, decB);

    // 两数相等
    if (compare_numbers(intA, decA, intB, decB) == 0) {
        cout << "0." << string(N, '0') << '\n';
        return 0;
    }

    bool neg = false;
    if (compare_numbers(intA, decA, intB, decB) < 0) {
        neg = true;
        swap(intA, intB);
        swap(decA, decB);
    }

    // 最大小数位数
    int L = max(decA.size(), decB.size());

    // 小数补零对齐
    string decA_pad = decA + string(L - decA.size(), '0');
    string decB_pad = decB + string(L - decB.size(), '0');

    // 拼接整数+小数
    string A_full = intA + decA_pad;
    string B_full = intB + decB_pad;

    // 补零使长度一致，方便减法
    int M = max(A_full.size(), B_full.size());
    A_full = string(M - A_full.size(), '0') + A_full;
    B_full = string(M - B_full.size(), '0') + B_full;

    string diff_str = subtract_fixed(A_full, B_full);  // 长度为 M

    // 分割整数和小数
    string int_part = diff_str.substr(0, M - L);
    string dec_part = diff_str.substr(M - L, L);

    string final_int, final_dec;

    if (L <= N) {
        // 小数位数不足，直接补零
        final_int = trim_leading_zeros(int_part);
        final_dec = dec_part + string(N - L, '0');
    } else {
        // 保留 N 位，看第 N+1 位（下标 N）
        string keep = dec_part.substr(0, N);
        char round_digit = dec_part[N];

        if (round_digit >= '5') {
            // 整体加 1（整数部分 + 保留位）
            string whole = int_part + keep;
            whole = add_one(whole);

            int total_len = whole.size();
            int dec_len = N;
            int int_len = total_len - dec_len;

            final_int = whole.substr(0, int_len);
            final_dec = whole.substr(int_len, dec_len);
        } else {
            final_int = int_part;
            final_dec = keep;
        }

        final_int = trim_leading_zeros(final_int);
    }

    // 输出
    if (neg) cout << '-';
    cout << final_int << '.' << final_dec << '\n';

    return 0;
}