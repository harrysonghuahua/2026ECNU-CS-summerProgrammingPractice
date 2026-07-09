#include<bits/stdc++.h>
using namespace std;
int main(){
    const int MAXN = 20;
    long long dp0[MAXN+1], dp1[MAXN+1], dp2[MAXN+1];
    dp0[0]=1;
    dp1[0]=0;
    dp2[0]=0;
    for(int i = 1; i <= MAXN; i++){
        dp0[i] = dp0[i - 1] + dp2[i - 1];
        dp1[i] = dp0[i - 1] + dp1[i - 1];
        dp2[i] = dp1[i - 1];

    }
    int n;
    while(cin >> n && n != -1){
        cout << dp0[n] + dp1[n] + dp2[n] << endl;
    }
}