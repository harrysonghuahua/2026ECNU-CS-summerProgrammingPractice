#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    cin.ignore();  // 吃掉第一行末尾换行

    for (int t = 0; t < T; ++t) {
        string line;
        getline(cin, line);

        set<string> words;
        string word;

        for (char ch : line) {
            if (isalpha(ch)) {          // 当前字符是字母
                word.push_back(ch);
            } else {
                if (!word.empty()) {
                    words.insert(word);
                    word.clear();
                }
            }
        }
        if (!word.empty()) words.insert(word);  // 处理结尾单词

        cout << "case #" << t << ":\n";
        bool first = true;
        for (const string& w : words) {
            if (!first) cout << ' ';
            cout << w;
            first = false;
        }
        cout << '\n';
    }
    return 0;
}