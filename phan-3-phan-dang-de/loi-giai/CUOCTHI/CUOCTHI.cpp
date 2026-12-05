// CUOCTHI - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 36: code ct+
#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    int n;
    ll k, m;
    cin >> n >> k >> m;
    ll R = 0, S = 0;
    static ll r[1000005];    // sửa: bản gốc khai báo mảng 8 MB trong main (tràn stack)

    for (int i = 1; i <= n; i++) {
        ll x;
        cin >> x;

        R += (x + k - 1) / k;
        S += x;

        r[i] = (x - 1) % k + 1;
    }

    sort(r + 1, r + n + 1);

    ll mn = (S + k - 1) / k;
    ll dmx = R - mn;

    ll d = 0, cost = 0;

    for (int i = 1; i <= n && d < dmx; i++) {
        if (cost + r[i] > m)
            break;

        cost += r[i];
        d++;
    }

    if (d < dmx) {
        d += min(dmx - d, (m - cost) / k);
    }

    cost = 0;

    for (int i = 1; i <= n && i <= d; i++) {
        cost += r[i];
    }

    if (d > n) {
        cost += (d - n) * k;
    }

    cout << R - d << ' ' << cost;

    return 0;
}
