#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
using namespace std;

// 生成前30个素数，足够覆盖25位数字
vector<int> get_primes() {
    vector<int> p;
    int num = 2;
    while (p.size() < 30) {
        bool is_p = true;
        for (int x : p) {
            if (num % x == 0) {
                is_p = false;
                break;
            }
        }
        if (is_p) p.push_back(num);
        num++;
    }
    return p;
}

// 分割逗号字符串为数字数组
vector<int> split_str(string s) {
    vector<int> res;
    stringstream ss(s);
    string part;
    while (getline(ss, part, ',')) {
        res.push_back(stoi(part));
    }
    return res;
}

int main() {
    vector<int> prime = get_primes();
    int T;
    cin >> T;
    cin.ignore(); // 吃掉换行
    for (int case_id = 0; case_id < T; case_id++) {
        string line;
        getline(cin, line);
        stringstream ss(line);
        string sa, sb;
        ss >> sa >> sb;
        vector<int> A = split_str(sa);
        vector<int> B = split_str(sb);

        // 反转：让数组下标0 = 第1位（个位，最低位）
        reverse(A.begin(), A.end());
        reverse(B.begin(), B.end());

        vector<int> sum;
        int carry = 0;
        int max_len = max(A.size(), B.size());
        for (int i = 0; i < max_len || carry > 0; i++) {
            int a = (i < A.size()) ? A[i] : 0;
            int b = (i < B.size()) ? B[i] : 0;
            int base = prime[i]; // 第i+1位的基底prime[i]
            int total = a + b + carry;
            int cur = total % base;
            carry = total / base;
            sum.push_back(cur);
        }

        // 恢复高位在前，用于输出
        reverse(sum.begin(), sum.end());

        // 输出
        cout << "case #" << case_id << ":" << endl;
        for (int i = 0; i < sum.size(); i++) {
            if (i > 0) cout << ",";
            cout << sum[i];
        }
        cout << endl;
    }
    return 0;
}