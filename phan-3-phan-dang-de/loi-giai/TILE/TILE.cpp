// TILE - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 14: code c++
#include <bits/stdc++.h>
using namespace std;

#define ll long long

const ll MOD = 998244853;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    ll a, b, c;
    cin >> n >> a >> b >> c;

    ll f0 = 1;
    ll f1 = 0;
    ll f2 = 0;

    for (int i = 1; i <= n; i++) {
        ll f3 = a % MOD * f0 % MOD;

        if (i >= 2)
            f3 = (f3 + b % MOD * f1) % MOD;

        if (i >= 3)
            f3 = (f3 + c % MOD * f2) % MOD;

        f2 = f1;
        f1 = f0;
        f0 = f3;
    }

    cout << f0 << '\n';
    return 0;
}
