// CAPSO2 - Đếm các cặp số (HSG9 quận Cầu Giấy 2019-2020, bài 1)
// Dạng 1: Duyệt 1 biến + đếm biến còn lại bằng công thức.
// x <= y và x*y <= b => x <= sqrt(b) ~ 31623. Với mỗi x, y thuộc [lo, hi]:
//   lo = max(x, ceil(a/x), ceil(c/2) - x),  hi = min(b/x, floor(d/2) - x).
#include <bits/stdc++.h>
using namespace std;
int main() {
    if (fopen("CAPSO2.INP", "r")) { freopen("CAPSO2.INP", "r", stdin); freopen("CAPSO2.OUT", "w", stdout); }
    long long a, b, c, d; cin >> a >> b >> c >> d;
    long long cnt = 0;
    for (long long x = 1; x * x <= b; x++) {
        long long lo = max({x, (a + x - 1) / x, (c + 1) / 2 - x});
        long long hi = min(b / x, d / 2 - x);
        if (hi >= lo) cnt += hi - lo + 1;
    }
    cout << cnt << "\n";
}
