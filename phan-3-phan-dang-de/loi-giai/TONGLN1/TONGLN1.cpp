#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ll n;
    cin >> n;

    // d = ước nguyên tố nhỏ nhất của n
    ll d = 1;

    for (ll i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            d = i;
            break;
        }
    }

    if (d == 1)
        cout << n - 2 << '\n';
    else
        cout << n - d << '\n';

    return 0;
}
