// TONGCS1 - Tổng các chữ số (HSG9 quận Cầu Giấy 2019-2020, bài 2)
// Dạng 1 + 5: Tham lam. Số nhỏ nhất có tổng chữ số s: ít chữ số nhất => dùng nhiều chữ số 9,
//   chữ số đầu là phần dư s % 9 (nếu khác 0). Ví dụ s = 12 -> "3" + "9" = 39.
#include <bits/stdc++.h>
using namespace std;
int main() {
    if (fopen("TONGCS1.INP", "r")) { freopen("TONGCS1.INP", "r", stdin); freopen("TONGCS1.OUT", "w", stdout); }
    long long n; cin >> n;
    int s = 0;
    while (n) { s += n % 10; n /= 10; }
    string res = (s % 9 ? to_string(s % 9) : "") + string(s / 9, '9');
    cout << res << "\n";
}
