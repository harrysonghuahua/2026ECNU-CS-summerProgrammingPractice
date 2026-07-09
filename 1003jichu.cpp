#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;
string int128_to_string(__int128 x){
    if(x==0) return "0";
    bool neg = false;
    if (x < 0) {
        neg = true;
        x = -x;
    }
    string s;
    while (x > 0) {
        int d = x % 10;
        s.push_back('0' + d);
        x /= 10;
    }
    if(neg) s.push_back('-');
    reverse(s.begin(), s.end());
    return s;
}
int main(){
    int T;
    cin >> T;
    for(int case_id = 0; case_id < T; case_id++){
        string s;
        cin >> s;
        int n = s.length();
        //去重
        vector<char> chars;
        for (int i = 0; i < n; i++){
            bool found = false;
            for( int j = 0; j < (int)chars.size(); j++){
                if(chars[j] == s[i]){
                    found = true;
                    break;}
                }
                if(!found) chars.push_back(s[i]);
            }
        int cnt = chars.size();
        int B = (cnt >= 2 ? cnt : 2);
        //预计算B的幂
        vector<__int128> powB(n);
        powB[0] = 1;
        for(int i = 1; i < n; i++){
            powB[i] = powB[i - 1] * B;
        }
        //每个字符权重
        vector<__int128>weight(chars.size(),0);
        for (int i = 0; i < n; i ++){
            char c = s[i];
            for(int j = 0; j < (int)chars.size(); j++){
                if(chars[j] == c){
                    weight[j] += powB[n-1-i];
                    break;
                }
            }
        }
        //字符排序
        char first = s[0];
        //冒泡
        for (int i = 0; i < (int)chars.size() - 1; i++) {
            for (int j = 0; j < (int)chars.size() - 1 - i; j++) {
                char a = chars[j], b = chars[j + 1];
                bool needSwap = false;

                // 如果 b 是首位，则 b 应在前，需要交换
                if (b == first) {
                    needSwap = true;
                } 
                // 如果 a 不是首位（且 b 也不是首位），比较权重
                else if (a != first) {
                    // 找到 a 和 b 在 weight 中的下标
                    int idxA = -1, idxB = -1;
                    for (int k = 0; k < (int)chars.size(); k++) {
                        if (chars[k] == a) idxA = k;
                        if (chars[k] == b) idxB = k;
                    }
                    if (weight[idxA] < weight[idxB]) needSwap = true;
                }
                // 若 a 是首位，则 a 应在前，不交换
                if (needSwap) {
                    swap(chars[j], chars[j + 1]);
                }
            }
        }
        // 5. 分配数字：首位分配 1，其余依次分配 0, 2, 3, ...
        int digit[256] = {0};                // char 做下标，初始全 0
        digit[(unsigned char)first] = 1;     // 首位必须非零
        int cur = 0;
        for (int i = 0; i < (int)chars.size(); i++) {
            char c = chars[i];
            if (c == first) continue;
            while (cur == 1) cur++;          // 跳过数字 1（已分配给首位）
            digit[(unsigned char)c] = cur;
            cur++;
        }

        // 6. 计算最终数值（B 进制多项式求和）
        __int128 result = 0;
        for (int i = 0; i < n; i++) {
            int d = digit[(unsigned char)s[i]];
            result += (__int128)d * powB[n - 1 - i];
        }
         // 7. 输出
        cout << "case #" << case_id << ":" << endl;
        cout << int128_to_string(result) << endl;
    }
    return 0;
    
}