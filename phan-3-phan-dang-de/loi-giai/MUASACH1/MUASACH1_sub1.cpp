// MUASACH1 - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 39: code c++
#include <bits/stdc++.h>
#define ll long long
using namespace std;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, k;
    cin >> n >> k;

    ll a[105];

    for (int i = 1; i <= n; i++)
        cin >> a[i];

    while (k--) {
        ll s;
        cin >> s;

        int ans = 0;

        for (int l = 1; l <= n; l++) {
            for (int r = l; r <= n; r++) {
                ll sum = 0;
                ll mx = 0;

                for (int i = l; i <= r; i++) {
                    sum += a[i];

                    ll g = a[i] - a[i] / 2;
                    mx = max(mx, g);
                }

                if (sum - mx <= s)
                    ans = max(ans, r - l + 1);
            }
        }

        cout << ans << '\n';
    }

    return 0;
}
