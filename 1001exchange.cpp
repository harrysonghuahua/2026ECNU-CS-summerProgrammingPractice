#include<iostream>
#include<string>
#include<cmath>
#include<algorithm>
using namespace std;
int chartoval(char c){
    if(c>='0'&&c<='9')return c-'0';
    if(c>='A'&&c<='Z')return c-'A'+10;
    if(c>='a'&&c<='z')return c-'a'+10;
    return -1;

}
long long abasetodecimal(const string& s, int base){
    int pointpos=s.find('.');
    long long result = 0.0;
    //整数,霍纳res=res*base+digit)
    int start = 0;
    int end = (pointpos==string::npos)?s.length():pointpos;
    for(int i = start; i<end; i++){
        result = result*base+chartoval(s[i]);


    }
    //小数，累加digit/base权重
    if(pointpos!=string::npos){
        long long fraction = 0.0;
        long long power = 1.0/base;
        for(long long i = pointpos+1;i<s.length();i++){
            fraction+=chartoval(s[i])*power;
            power/=base;
        }
        result += fraction;

    }
    return result;


}
char valtochar(long long val){
    if(val<10)return '0'+val;
    return 'A'+(val-10);
}
string decimaltobaseb(double num,int B,int maxfractiondigits=10){
    if(B<2||B>36)return "ERROR";
    string result;
    bool isnegative=false;
    if (num<0){
        isnegative=true;
        num=-num;

    }
    //整数
    long long integerpart = (long long)num;
    if(integerpart==0){
        result = "0";
    }
    else{
        string intstr;
        while(integerpart>0){
            long long remainder = integerpart%B;
            intstr.push_back(valtochar(remainder));
            integerpart /= B;
        }
        reverse(intstr.begin(),intstr.end());
        result=intstr;

    }
    //小数
    long long fractionpart=num-(long long)num;
    if (fractionpart>0){
        result.push_back('.');
        long long count = 0;
        while(fractionpart>0&&count<maxfractiondigits){
            fractionpart*=B;
            int digit = (int)fractionpart;
            result.push_back(valtochar(digit));
            fractionpart -= digit;
            count++;
        }
    }
    if(isnegative) result="-"+result;
    return result;
}  
int main(){
    int A,B;
    string n;
    cin>>A>>n>>B;
    long long d=abasetodecimal(n, A);
    string ans = decimaltobaseb(d, B);
    cout<<ans<<endl;

}