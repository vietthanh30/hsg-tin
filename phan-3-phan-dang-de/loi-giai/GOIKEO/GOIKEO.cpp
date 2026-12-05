// GOIKEO - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 71: Code c++
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 1000005;
ll a[N], pre[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    sort(a + 1, a + n + 1);

    pre[0] = 0;
    for (int i = 1; i <= n; i++) pre[i] = pre[i-1] + a[i];
    ll tot = pre[n];
    ll maxX = tot / m;
    ll res = LLONG_MAX;

    for (int l = 1; l + m - 1 <= n; l++) {
        int r = l + m - 1;
        ll sum = pre[r] - pre[l-1];
        ll x1 = min(sum / m, maxX);
        ll x2 = min(sum / m + 1, maxX);

        for (ll x : {x1, x2}) {
            int t = int(upper_bound(a + l, a + r + 1, x) - a) - 1;
            ll cntL = 0, sumL = 0, cntR = 0, sumR = 0;
            if (t >= l) {
                cntL = t - l + 1;
                sumL = pre[t] - pre[l-1];
            }
            if (t < r) {
                cntR = r - t;
                sumR = pre[r] - pre[t];
            }
            ll d1 = x * cntL - sumL;
            ll d2 = sumR - x * cntR;
            if (d1 < 0) d1 = 0;
            if (d2 < 0) d2 = 0;
            res = min(res, max(d1, d2));
        }
    }

    if (res == LLONG_MAX) res = 0;
    cout << res << "\n";
    return 0;
}
