#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    // s: tổng a[1..i], nho: tổng tiền tố nhỏ nhất trong s[0..i - 1]
    ll s = 0, nho = 0, ans = LLONG_MIN;
    for (int i = 1; i <= n; i++) {
        ll x;
        cin >> x;
        s += x;
        ans = max(ans, s - nho);
        nho = min(nho, s);
    }

    cout << ans << '\n';
    return 0;
}
