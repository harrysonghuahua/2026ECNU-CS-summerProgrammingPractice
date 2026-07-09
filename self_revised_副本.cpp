#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    ll s;
    cin >> n >> s;
    vector<int> heights(n);
    for (int i = 0; i < n; ++i) {
        cin >> heights[i];
    }

    // 找山谷最低点
    int minPos = 0;
    for (int i = 1; i < n; ++i) {
        if (heights[i] < heights[minPos]) {
            minPos = i;
        }
    }

    // 计算整数水位 H 时的蓄水量
    auto calcVolume = [&](ll H) -> ll {
        if (H <= heights[minPos]) return 0;
        int L = minPos, R = minPos;
        while (L > 0 && heights[L - 1] < H) --L;
        while (R < n - 1 && heights[R + 1] < H) ++R;
        ll width = R - L + 1;
        ll sumH = 0;
        for (int i = L; i <= R; ++i) sumH += heights[i];
        return width * H - sumH;
    };

    // 二分查找整数水位 H
    ll lo = 0, hi = 1000 + s + 1;
    ll H = lo;
    while (lo <= hi) {
        ll mid = (lo + hi) / 2;
        if (calcVolume(mid) <= s) {
            H = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }

    // 计算整数水位 H 时已用水量
    ll used = calcVolume(H);
    ll remain = s - used;
    if (remain == 0) {
        cout << H << '\n';
        return 0;
    }

    // 精确水位在 (H, H+1) 之间
    // 关键修正：区间应基于 H+1 计算，而不是 H
    int L = minPos, R = minPos;
    while (L > 0 && heights[L - 1] < H + 1) --L;
    while (R < n - 1 && heights[R + 1] < H + 1) ++R;

    ll width = R - L + 1;
    ll sumHeights = 0;
    for (int i = L; i <= R; ++i) {
        sumHeights += heights[i];
    }

    // 由 width * level - sumHeights = s 解出 level = (s + sumHeights) / width
    ll numerator = s + sumHeights;
    ll denominator = width;
    ll g = gcd(numerator, denominator);
    numerator /= g;
    denominator /= g;

    ll intPart = numerator / denominator;
    ll fracNum = numerator % denominator;

    if (fracNum == 0) {
        cout << intPart << '\n';
    } else if (intPart == 0) {
        cout << fracNum << '/' << denominator << '\n';
    } else {
        cout << intPart << '+' << fracNum << '/' << denominator << '\n';
    }

    return 0;
}