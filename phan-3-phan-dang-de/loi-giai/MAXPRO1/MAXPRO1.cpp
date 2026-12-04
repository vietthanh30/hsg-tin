#include <bits/stdc++.h>
using namespace std;

#define ll long long

ll m;

// Nhân Ấn Độ: x * y % m mà không tràn số (x, y >= 0)
ll nhan(ll x, ll y) {
    if (y == 0)
        return 0;

    ll res = nhan(x, y / 2);
    res = (res * 2) % m;

    if (y % 2 == 1)
        res = (res + x) % m;

    return res;
}

int main() {
    ll a[3];
    cin >> a[0] >> a[1] >> a[2] >> m;

    sort(a, a + 3);

    // Số ở giữa âm thì lấy tích 2 số đầu, ngược lại lấy tích 2 số cuối
    if (a[1] >= 0)
        cout << nhan(a[1] % m, a[2] % m) << '\n';
    else
        cout << nhan(-a[0] % m, -a[1] % m) << '\n';

    return 0;
}
