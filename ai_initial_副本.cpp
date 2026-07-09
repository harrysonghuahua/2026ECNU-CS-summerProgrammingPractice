#include<bits/stdc++.h>

using namespace std;

using ll = long long;
int n;
ll s;
vector<int> a;
int minPos;

// 计算水位为 H 时的蓄水量（H 为整数）
ll calc(ll H) {
    if (H <= a[minPos]) return 0;  // 水位不高于最低点，不可能存水

    int L = minPos, R = minPos;
    // 向左扩展，只包含高度严格小于 H 的位置
    while (L > 1 && a[L - 1] < H) L--;
    // 向右扩展
    while (R < n && a[R + 1] < H) R++;

    ll vol = 0;
    for (int i = L; i <= R; ++i) {
        vol += H - a[i];
    }
    return vol;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> s;
    a.resize(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    // 找最低点（若有多个，任取其一）
    minPos = 1;
    for (int i = 2; i <= n; ++i) {
        if (a[i] < a[minPos]) minPos = i;
    }

    // 二分水位的整数部分 h
    // 上界：高度最大 1000，总水量最多 1e6，宽度最小为 1，所以水位不会超过 1000 + 1e6 + 1
    ll lo = 0, hi = 1000 + s + 1;
    while (lo < hi) {
        ll mid = (lo + hi + 1) / 2;
        if (calc(mid) <= s)
            lo = mid;
        else
            hi = mid - 1;
    }
    ll h = lo;

    ll vol_h = calc(h);
    ll rem = s - vol_h;          // 多余的水量（小于下一个整数高度能容纳的量）

    if (rem == 0) {
        cout << h << '\n';
        return 0;
    }

    // 确定水位在 (h, h+1) 时的覆盖区间 [L, R]
    // 阻断条件：高度 >= h+1 的位置会阻挡水
    int L = minPos, R = minPos;
    while (L > 1 && a[L - 1] < h + 1) L--;
    while (R < n && a[R + 1] < h + 1) R++;

    ll sum_a = 0;
    for (int i = L; i <= R; ++i) sum_a += a[i];

    ll k = R - L + 1;                // 区间长度
    ll numerator = s + sum_a;        // H = numerator / k
    ll int_part = numerator / k;
    ll frac_num = numerator % k;     // 分数部分分子

    if (frac_num == 0) {
        cout << int_part << '\n';
    } else {
        ll g = gcd(frac_num, k);
        frac_num /= g;
        ll den = k / g;
        if (int_part == 0) {
            cout << frac_num << '/' << den << '\n';
        } else {
            cout << int_part << '+' << frac_num << '/' << den << '\n';
        }
    }

    return 0;
}