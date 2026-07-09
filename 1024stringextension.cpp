#include <bits/stdc++.h>
using namespace std;
int main(){
    string s;
    cin >> s;
    string res;
    int n = s.size();
    for(int i = 0; i < n; i++){
        if(i == n-1){
            res += s[i];
            continue;}
        int j = i + 1;
        while(j < n && s[j] == s[i])j++;
        if(j == n){
            res += s[i];
        }else if(s[j]>s[i]){
            res+=s[i];
            res+=s[i];
        }else{res+=s[i];}
    }cout<<res<<endl;
}