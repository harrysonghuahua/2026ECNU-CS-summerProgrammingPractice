#include<iostream>
#include<algorithm>
#include<cmath>
#include<string>
using namespace std;
int chartoval(char c){
    if(c>='0'&&c<='9')return c-'0';
    char up = toupper(c);//转大写
    return up - 'A' +10;
}
//沟槽的
long long gcd( long long a, long long b){
    while(b!=0){
        long long tmp = b;
        b=a%b;
        a=tmp;
    }
    return a;
}
int main(){
    int R ;
    string s;
    cin>>R>>s;
    bool neg = false;
    int posdot=-1;
    string intstr,fracstr;
    //nega
    if(s[0]=='-'){
        neg=true;
        s=s.substr(1);
    }
    //finddot
    for(int i = 0;i<s.size();i++){
        if(s[i]=='.'){
            posdot= i;
            break;
        }
    }
    if(posdot==-1){
        intstr = s;
        fracstr = "";
    }else{
        intstr=s.substr(0,posdot);
        fracstr=s.substr(posdot+1);

    }
    long long intnum=0;
    for(char c:intstr){
        intnum=intnum*R+chartoval(c);
    }
    long long fracnum=0;
    int k = fracstr.size();
    long long basepow=1;
    for(int i = 0;i<k;i++) basepow*=R;
    for(char c : fracstr){
        fracnum=fracnum*R+chartoval(c);

    }
    long long total = intnum*basepow+fracnum;
    if(neg) total=-total;
    if(total == 0){
        cout<<0<<endl;
        return 0;
    }
    long long absnum=total<0?-total:total;
    long long g = gcd(absnum,basepow);
    long long simpnum=total/g;
    long long simpden=basepow/g;
    long long A = simpnum/simpden;
    long long B = abs(simpnum)%simpden;
    if (B == 0) {
        cout << A << endl;
    } else if (A == 0) {
        cout << B << " " << simpden << endl;
    } else {
        cout << A << " " << B << " " << simpden << endl;
    }

    return 0;
}