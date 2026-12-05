// DAYDEN - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 91: code sub2
#include <bits/stdc++.h>
using namespace std;

#define ll long long

const int MAX_N = 100005;
ll diff[MAX_N];  // Mảng chênh lệch
ll den[MAX_N];   // Trạng thái thực tế của đèn

int main() {
    ios::sync_with_stdio(0); cin.tie(0);

    ll n, m, q, k;
    cin >> n >> m >> q >> k;

    // Bước 1: Xử lý M lệnh bằng mảng chênh lệch
    while (m--) {
        ll x;
        cin >> x;
        ll l = max(1LL, x - k);
        ll r = min(n, x + k);
        diff[l] += 1;
        if (r + 1 <= n) diff[r + 1] -= 1;
    }

    // Bước 2: Duyệt qua mảng để xác định trạng thái thực tế của từng bóng đèn
    ll sum = 0;
    for (ll i = 1; i <= n; i++) {
        sum += diff[i];
        den[i] = sum % 2; // 0: Vàng, 1: Đỏ
    }

    // Bước 3: Xử lý Q truy vấn trong O(1)
    while (q--) {
        ll p;
        cin >> p;
        cout << (den[p] == 1 ? "D\n" : "V\n");
    }

    return 0;
}
