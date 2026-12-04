#include <bits/stdc++.h>
using namespace std;

#define ll long long

const ll L = 1000000;

int n, k;
ll a[1005];

// Vị trí của trạm thứ i khi cắt vòng tròn tại trạm s
ll vi_tri(int s, int i) {
    if (s + i < n)
        return a[s + i];

    return a[s + i - n] + L;
}

// Với phạm vi R, mỗi trạm phát phủ một cung dài 2R; có phủ hết bằng k trạm không
bool check(ll R) {
    for (int s = 0; s < n; s++) {
        int d = 0;
        int i = 0;

        while (i < n && d <= k) {
            ll dau = vi_tri(s, i);
            d++;

            while (i < n && vi_tri(s, i) - dau <= 2 * R)
                i++;
        }

        if (d <= k)
            return true;
    }

    return false;
}

int main() {
    cin >> n;

    for (int i = 0; i < n; i++)
        cin >> a[i];

    cin >> k;

    sort(a, a + n);

    ll l = 0, r = L;

    while (l < r) {
        ll mid = (l + r) / 2;

        if (check(mid))
            r = mid;
        else
            l = mid + 1;
    }

    cout << l << '\n';
    return 0;
}
