// TIMSO6 - Tìm số 6 (Tuyển sinh 10 chuyên Tin ĐHSP 2024-2025, bài 4)
// Dạng 6: Sinh tất cả trường hợp + tìm kiếm nhị phân.
// Nhận xét: số có chữ số tăng nghiêm ngặt <=> một tập con của {1..9} (chữ số 0 chỉ đứng
//   một mình vì không thể đứng đầu). Chỉ có 2^9 - 1 = 511 số như vậy (+ số 0).
//   Sinh hết bằng bitmask, sắp xếp, mỗi truy vấn dùng upper_bound. T tới 1e6 -> I/O nhanh.
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    if (fopen("TIMSO6.INP", "r")) { freopen("TIMSO6.INP", "r", stdin); freopen("TIMSO6.OUT", "w", stdout); }
    vector<long long> v = {0};
    for (int mask = 1; mask < (1 << 9); mask++) {
        long long x = 0;
        for (int d = 1; d <= 9; d++) if (mask >> (d - 1) & 1) x = x * 10 + d;
        v.push_back(x);
    }
    sort(v.begin(), v.end());
    int t; cin >> t;
    string out;
    while (t--) {
        long long a; cin >> a;
        out += to_string(*(upper_bound(v.begin(), v.end(), a) - 1)) + "\n";
    }
    cout << out;
}
