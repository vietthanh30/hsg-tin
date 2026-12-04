#include <bits/stdc++.h>
using namespace std;

#define ll long long

const int Q = 2005;

// hang[i], xoay_hang[i]: lượt i dịch hàng nào, sang phải bao nhiêu ô
// cot[i], xoay_cot[i]: lượt i dịch cột nào, xuống dưới bao nhiêu ô
ll hang[Q], xoay_hang[Q], cot[Q], xoay_cot[Q];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n;
    int q;
    cin >> n >> q;

    for (int i = 1; i <= q; i++) {
        ll p, x, y;
        cin >> p >> x >> y;

        // Vị trí ban đầu của p
        ll r = (p - 1) / n + 1;
        ll c = (p - 1) % n + 1;

        // Áp dụng các lượt dịch trước đó
        for (int j = 1; j < i; j++) {
            if (hang[j] == r)
                c = (c - 1 + xoay_hang[j]) % n + 1;
            if (cot[j] == c)
                r = (r - 1 + xoay_cot[j]) % n + 1;
        }

        // Dịch hàng r để p về cột y, rồi dịch cột y để p về hàng x
        ll d1 = ((y - c) % n + n) % n;
        ll d2 = ((x - r) % n + n) % n;

        hang[i] = r;
        xoay_hang[i] = d1;
        cot[i] = y;
        xoay_cot[i] = d2;

        cout << min(d1, n - d1) + min(d2, n - d2) << '\n';
    }

    return 0;
}
