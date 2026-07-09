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
    
    vector<int> heights(n + 1);  // 1-indexed，地面高度
    for (int i = 1; i <= n; ++i) {
        cin >> heights[i];
    }

    // 找到山谷最低点位置
    int minPos = 1;
    for (int i = 2; i <= n; ++i) {
        if (heights[i] < heights[minPos]) {
            minPos = i;
        }
    }

    // 计算整数水位 H 时的蓄水量
    // 利用山谷单谷性质：从最低点向两侧扩展，直到遇到高度 ≥ H 的"墙壁"
    auto calcVolume = [&](ll H) -> ll {
        if (H <= heights[minPos]) return 0;
        
        int L = minPos, R = minPos;
        while (L > 1 && heights[L - 1] < H) --L;
        while (R < n && heights[R + 1] < H) ++R;
        
        ll width = R - L + 1;
        ll sumHeights = accumulate(heights.begin() + L, heights.begin() + R + 1, 0LL);
        return width * H - sumHeights;
    };

    // 二分查找水位的整数部分 h
    // 目标：找到最大的 h 使得 calcVolume(h) ≤ s
    ll lo = 0, hi = 1000 + s + 1;  // 上界：最大高度 + 最大可能降雨量
    while (lo < hi) {
        ll mid = (lo + hi + 1) / 2;
        if (calcVolume(mid) <= s) {
            lo = mid;
        } else {
            hi = mid - 1;
        }
    }
    ll h = lo;

    // 若整数水位恰好满足，直接输出
    ll vol = calcVolume(h);
    if (vol == s) {
        cout << h << '\n';
        return 0;
    }

    // 水位在 (h, h+1) 区间内，计算精确分数
    // 覆盖区间：所有高度 ≤ h 的位置（即高度 < h+1 的位置）
    int L = minPos, R = minPos;
    while (L > 1 && heights[L - 1] < h + 1) --L;
    while (R < n && heights[R + 1] < h + 1) ++R;

    ll k = R - L + 1;  // 区间长度
    ll sumHeights = accumulate(heights.begin() + L, heights.begin() + R + 1, 0LL);
    
    // 由 k * H - sumHeights = s 解出 H = (s + sumHeights) / k
    ll numerator = s + sumHeights;
    ll intPart = numerator / k;
    ll fracNum = numerator % k;

    if (fracNum == 0) {
        cout << intPart << '\n';
    } else {
        ll g = gcd(fracNum, k);
        fracNum /= g;
        ll den = k / g;
        if (intPart == 0) {
            cout << fracNum << '/' << den << '\n';
        } else {
            cout << intPart << '+' << fracNum << '/' << den << '\n';
        }
    }

    return 0;
}