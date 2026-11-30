// TG2 - Thời gian (HSG9 Hà Nội 2022-2023, bài 1)
// Dạng 1: Toán cơ bản + định dạng output (in thêm số 0 ở đầu).
#include <bits/stdc++.h>
using namespace std;
int main() {
    if (fopen("TG.INP", "r")) { freopen("TG.INP", "r", stdin); freopen("TG.OUT", "w", stdout); }
    int n; cin >> n;
    while (n--) {
        int t; cin >> t;
        int total = 8 * 60 + t;
        printf("%02d:%02d\n", total / 60, total % 60);
    }
}
