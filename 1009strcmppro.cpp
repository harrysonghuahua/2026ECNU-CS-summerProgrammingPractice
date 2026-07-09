#include<iostream>
#include<string>
#include<vector>
#include<algorithm>
#include<sstream>
#include<cctype>
using namespace std;
bool getnumber(const string& s, long long &num){
    num = 0;
    bool hasnum = false;
    for(char c : s){
        if(isdigit(c)){
            hasnum = true;
            num = num * 10 + (c - '0');

        }
    }
    return hasnum;
}
bool cmp(const string &a, const string &b){
    long long na,nb;
    bool ha = getnumber(a, na);
    bool hb = getnumber(b, nb);
    if(!ha&&!hb)return a < b;
    if(!ha && hb)return true;
    if(ha && !hb)return false;
    if(na !=nb)return na < nb;
    return a < b;

}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<string> v;
    string s;
    while(cin >> s){
        v.push_back(s);
    }
    sort(v.begin(), v.end(), cmp);
    for(int i = 0; i < v.size(); i++){
        if(i)cout << " ";
        cout << v[i];
    }
    return 0;
}