#include <bits/stdc++.h>
using namespace std;

#define ll long long

// Căn bậc hai nguyên, chỉnh lại sai số của số thực
ll can_nguyen(ll x) {
    ll r = sqrtl((long double)x);

    while (r * r > x)
        r--;

    while ((r + 1) * (r + 1) <= x)
        r++;

    return r;
}

int main() {
    ll n, x;
    cin >> n >> x;

    // base = tích các thừa số nguyên tố có số mũ lẻ trong x
    ll base = 1;

    for (ll i = 2; i * i <= x; i++) {
        int cnt = 0;

        while (x % i == 0) {
            x /= i;
            cnt++;
        }

        if (cnt % 2 == 1)
            base *= i;
    }

    if (x > 1)
        base *= x;

    // Y = base * c^2 <= n
    cout << can_nguyen(n / base) << '\n';
    return 0;
}
