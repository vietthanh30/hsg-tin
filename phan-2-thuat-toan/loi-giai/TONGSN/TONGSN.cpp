// TONGSN - tự viết (sách chỉ có đoạn hàm)
#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    // Ghép các chữ số liên tiếp thành số, gặp chữ cái thì cộng vào tổng
    ll tong = 0, so = 0;
    for (char c : s)
        if (isdigit(c))
            so = so * 10 + (c - '0');
        else {
            tong += so;
            so = 0;
        }
    tong += so;

    cout << tong << '\n';
    return 0;
}
