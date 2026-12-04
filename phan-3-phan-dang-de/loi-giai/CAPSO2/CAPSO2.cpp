#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ll a, b, c, d;
    cin >> a >> b >> c >> d;

    ll ans = 0;

    // x <= y và x * y <= b nên x <= sqrt(b)
    for (ll x = 1; x * x <= b; x++) {
        ll lo = max({x, (a + x - 1) / x, (c + 1) / 2 - x});
        ll hi = min(b / x, d / 2 - x);

        if (hi >= lo)
            ans += hi - lo + 1;
    }

    cout << ans << '\n';
    return 0;
}
