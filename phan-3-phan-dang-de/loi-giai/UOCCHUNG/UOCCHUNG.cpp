#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ll a, b;
    cin >> a >> b;

    ll g = gcd(a, b);

    if (g == 1) {
        cout << -1 << '\n';
        return 0;
    }

    // Ước lớn thứ hai của g là g / (ước nguyên tố nhỏ nhất của g)
    ll p = g;

    for (ll i = 2; i * i <= g; i++) {
        if (g % i == 0) {
            p = i;
            break;
        }
    }

    cout << g / p << '\n';
    return 0;
}
