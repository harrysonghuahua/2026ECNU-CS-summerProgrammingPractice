#include<iostream>
#include<algorithm>
#include<cmath>
#include<vector>

using namespace std;
int main(){
    long long n;
    cin >> n;
    vector<long long>x(n);
    for(long long i = 0; i < n; i ++){
        cin >> x[i];

    }
    sort(x.begin(), x.end());
    long long res = 0;
    for(long long i = 0; i < n-1; i += 2){
        res += x[i + 1] - x[i];
    }
    cout << res << endl;
}