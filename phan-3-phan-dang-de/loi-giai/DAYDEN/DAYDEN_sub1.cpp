// DAYDEN - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 89: code c++, sub1
#include <bits/stdc++.h>
using namespace std;

#define ll long long

const int MAX_N = 1005;
ll den[MAX_N];

int main() {
    ios::sync_with_stdio(0); cin.tie(0);

    ll n, m, q, k;
    cin >> n >> m >> q >> k;

    // Khởi tạo tất cả bóng đèn đều là màu vàng (0)
    memset(den, 0, sizeof(den));

    // Xử lý M lệnh điều khiển
    while (m--) {
        ll x;
        cin >> x;
        for (ll i = max(1LL, x - k); i <= min(n, x + k); i++) {
            if (den[i] == 0) den[i] = 1;
            else den[i] = 0;
        }
    }

    // Xử lý Q truy vấn
    while (q--) {
        ll p;
        cin >> p;
        if (den[p] == 1) cout << "D\n";
        else cout << "V\n";
    }

    return 0;
}
