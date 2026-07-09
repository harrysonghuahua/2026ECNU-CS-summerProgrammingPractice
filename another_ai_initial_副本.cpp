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
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    // 1. 找到最低点（取最左边的最低点，保证左右单调性划分正确）
    int p = 0;
    for (int i = 1; i < n; ++i) {
        if (a[i] < a[p]) p = i;
    }

    // 前缀和，用于 O(1) 区间求和
    vector<ll> pref(n);
    pref[0] = a[0];
    for (int i = 1; i < n; ++i) pref[i] = pref[i - 1] + a[i];
    auto rangeSum = [&](int l, int r) -> ll {
        if (l > r) return 0;
        return pref[r] - (l ? pref[l - 1] : 0);
    };

    // 2. 计算水位为 h 时的蓄水量（利用形状二分查找淹没边界）
    auto volume = [&](ll h) -> ll {
        if (h <= a[p]) return 0;          // 水面还没过最低点
        int leftWall = -1, rightWall = n;
        
        // 左边部分 [0, p] 单调不增，找最后一个 >= h 的位置
        int lo = 0, hi = p;
        while (lo <= hi) {
            int mid = (lo + hi) / 2;
            if (a[mid] >= h) {
                leftWall = mid;           // 候选挡板
                lo = mid + 1;             // 尝试找更靠右的挡板（更接近 p）
            } else {
                hi = mid - 1;
            }
        }
        int L = (leftWall == -1) ? 0 : leftWall + 1;

        // 右边部分 [p, n-1] 单调不减，找第一个 >= h 的位置
        lo = p, hi = n - 1;
        while (lo <= hi) {
            int mid = (lo + hi) / 2;
            if (a[mid] >= h) {
                rightWall = mid;
                hi = mid - 1;             // 尝试找更靠左的挡板（更接近 p）
            } else {
                lo = mid + 1;
            }
        }
        int R = (rightWall == n) ? n - 1 : rightWall - 1;

        if (L > R) return 0;              // 没有可蓄水的区间
        ll width = R - L + 1;
        return width * h - rangeSum(L, R);
    };

    // 3. 二分寻找满足 volume(H) <= s 的最大整数水位 H
    ll lo = a[p];                // V(a[p]) = 0 <= s
    ll hi = a[p] + s;           // V(hi) >= s 一定成立
    ll H = lo;
    while (lo <= hi) {
        ll mid = lo + (hi - lo) / 2;
        if (volume(mid) <= s) {
            H = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }

    // 4. 计算剩余水量和接水宽度，输出分数结果
    ll used = volume(H);
    ll remain = s - used;
    if (remain == 0) {
        cout << H << '\n';
        return 0;
    }

    // 宽度：水位超过 H 时，所有高度 <= H 的列都会进水
    int width = 0;
    for (int i = 0; i < n; ++i) {
        if (a[i] <= H) ++width;
    }

    ll g = gcd(remain, width);
    remain /= g;
    width /= g;

    if (H == 0) {
        cout << remain << '/' << width << '\n';
    } else {
        cout << H << '+' << remain << '/' << width << '\n';
    }

    return 0;
}