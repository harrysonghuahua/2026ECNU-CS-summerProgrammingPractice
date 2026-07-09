#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
int main()
{
    int n;
    long long s;
    cin >> n >> s;
    vector<int> a(n);
    for(int i = 0; i < n; i++){
        cin >> a[i];
    }
    int minh = 1001;
    int minpos = 0;
    for(int i = 0; i < n; i++){
        if(a[i] < minh){
            minh = a[i];
            minpos = i;
        }
    }
    int low = minh;
    int high = 1000 + s;
    int H = low;
    while(low <= high){
        int mid = (low+high)/2;
        int left = minpos, right = minpos;
        while(left>0&&a[left-1]<mid) left--;
        while(right<n-1 && a[right+1]<mid)right++;
        long long v= 0;
        for(int i = left; i <= right; i++){
            if(a[i] < mid) v += mid-a[i];

        }
        if(v <= s){
            H = mid;
            low = mid+1;

        }else{
            high = mid -1;
        }
    }
    int left = minpos, right = minpos;
    while(left > 0 && a[left-1] < H) left--;
    while(right<n - 1 && a[right+1] < H) right++;
    long long used = 0;
    for (int i = left; i <= right;i++){
        if(a[i]<H)used += H - a[i];
    }
    long long remain = s - used;
    if (remain == 0) {
        cout << H << endl;
        return 0;
    }
    int w = right-left+1, sum_a = 0;
    for(int i = 0; i < n; i++){
        if(a[i] < H){
            sum_a += a[i];
        }
    }
    long long numerator = s + sum_a;
    long long denominator = w;
    long long g = gcd(numerator, denominator);
    numerator /= g;
    denominator /= g;
    long long intPart = numerator / denominator;
    long long fracNum = numerator % denominator;
    if (fracNum == 0) {
        cout << intPart << endl;
    } else {
        if (intPart == 0)
            cout << fracNum << "/" << denominator << endl;
        else
            cout << intPart << "+" << fracNum << "/" << denominator << endl;
    }

    return 0;
}






