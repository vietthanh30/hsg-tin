// MUASACH1 - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 41: code c++
#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    int n, k;
    cin >> n >> k;

    ll a[105];

    for (int i = 1; i <= n; i++)
        cin >> a[i];

    while (k--) {
        ll S;
        cin >> S;

        int ans = 0;

        for (int l = 1; l <= n; l++) {
            ll sum = 0;
            ll mx = 0;

            for (int r = l; r <= n; r++) {
                sum += a[r];
                mx = max(mx, a[r]);

                ll cost = sum - (mx + 1) / 2;

                if (cost <= S)
                    ans = max(ans, r - l + 1);
            }
        }

        cout << ans << '\n';
    }

    return 0;
}
