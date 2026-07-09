#include<iostream>
#include<algorithm>
#include<vector>
#include<cstring>
#include<map>
using namespace std;
struct date{
    int day;
    string mon;
    int year;
    int sum;
};
map<string,int> mp;
bool cmp(const date &a,const date &b){
    return a.sum<b.sum?false:a.sum<b.sum;
}
int main(){
    string month[]={
      "pop","no","zip","zotz","tzec",
        "xul","yoxkin","mol","chen","yax",
        "zac","ceh","mac","kankin","muan",
        "pax","koyab","cumhu","uayet"  
    };
    for(int i = 0; i < 19; i++){
        mp[month[i]]=i;
    }
    int T;
    cin >> T;
    for(int t = 0; t < T; t++){
        int n;
        cin >> n;
        vector<date>a(n);
        for(int i = 0; i < n; i++){
            cin >> a[i].day;
            char ch;
            cin >> ch;
            cin >> a[i].mon>>a[i].year;
            a[i].sum = a[i].year * 365 + mp[a[i].mon] * 20 + a[i].day;
        }
        sort(a.begin(), a.end(),cmp);
        cout<<"case #"<<t<<":"<<endl;

        for(auto x:a){
            cout<<x.day<<". "<<x.mon<<" "<<x.year<<endl;
        }
    }

    return 0;

}