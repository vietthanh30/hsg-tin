#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ll x, y, z;
    cin >> x >> y >> z;

    // Điều kiện chặt nhất ở giây cuối: T0 * y + z * y >= z * x
    ll can = z * (x - y);
    ll ans = (can + y - 1) / y;

    cout << ans << '\n';
    return 0;
}
