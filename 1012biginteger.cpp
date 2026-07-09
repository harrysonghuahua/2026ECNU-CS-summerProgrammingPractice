#include <iostream>
#include <string>
#include <algorithm>   // 用于 reverse()
using namespace std;

// 函数：计算两个大整数字符串的和，返回结果字符串
string addBigInteger(const string& a, const string& b) {
    string result;          // 存储最终结果（先低位后高位，最后反转）
    int carry = 0;          // 进位，初始为 0
    int i = a.size() - 1;   // 指向 a 的最后一个字符（个位）
    int j = b.size() - 1;   // 指向 b 的最后一个字符（个位）

    // 循环条件：只要还有未处理的位，或者还有进位需要处理
    while (i >= 0 || j >= 0 || carry) {
        int sum = carry;    // 当前位的和，从进位开始

        // 如果 a 还有未处理的位，加上该位的数字（字符转数字）
        if (i >= 0) {
            sum += a[i] - '0';   // 字符 '0'~'9' 减去 '0' 得到 0~9
            i--;                 // 指针向左移动一位（更高位）
        }

        // 如果 b 还有未处理的位，同样加上
        if (j >= 0) {
            sum += b[j] - '0';
            j--;
        }

        // 当前位的结果 = sum 的个位，转化为字符存入 result 末尾
        result.push_back((sum % 10) + '0');

        // 新的进位 = sum 除以 10 的商（向更高位进位）
        carry = sum / 10;
    }

    // 上面构造的 result 是从个位到最高位的顺序，需要反转成正常阅读顺序
    reverse(result.begin(), result.end());

    return result;
}

int main() {
    string a, b;

    // 循环读取每一行的两个大整数，直到文件结束（EOF）
    // 注意：输入保证每行正好两个数，用空格分隔
    while (cin >> a >> b) {
        // 调用加法函数，输出结果
        cout << addBigInteger(a, b) << endl;
    }

    return 0;
}