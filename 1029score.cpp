#include <iostream>
#include <stack>
#include <string>
using namespace std;

int scoreOfParentheses(const string& s) {
    stack<int> st;
    st.push(0);                     // 初始分数容器，存放当前层累计分数

    for (char c : s) {
        if (c == '(') {
            st.push(0);             // 遇到左括号，压入一个新层，初始为0
        } else {                    // 遇到右括号
            int inner = st.top();   // 当前层内部分数
            st.pop();
            int outer = st.top();   // 上一层分数
            st.pop();
            // 计算当前括号对产生的分数
            int add = (inner == 0) ? 1 : 2 * inner;
            // 加到上一层
            st.push(outer + add);
        }
    }
    return st.top();
}

int main() {
    string s;
    cin >> s;
    cout << scoreOfParentheses(s) << endl;
    return 0;
}