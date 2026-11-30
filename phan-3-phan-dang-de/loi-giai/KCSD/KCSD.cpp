// KCSD - Tìm k chữ số đầu của n! (HSG9 Hà Nội 2019-2020, bài 1)
// Dạng 10: Số lớn - nhân số lớn với số nhỏ. 1000! có 2568 chữ số.
// Lưu số lớn dạng mảng các "chữ số" cơ số 10 (ngược: hàng đơn vị ở đầu).
#include <bits/stdc++.h>
using namespace std;
int main() {
    if (fopen("KCSD.INP", "r")) { freopen("KCSD.INP", "r", stdin); freopen("KCSD.OUT", "w", stdout); }
    int n, k; cin >> n >> k;
    vector<int> d = {1};
    for (int x = 2; x <= n; x++) {
        int carry = 0;
        for (size_t i = 0; i < d.size(); i++) {
            int cur = d[i] * x + carry;
            d[i] = cur % 10; carry = cur / 10;
        }
        while (carry) { d.push_back(carry % 10); carry /= 10; }
    }
    for (int i = (int)d.size() - 1; i >= (int)d.size() - k; i--) cout << d[i];
    cout << "\n";
}
