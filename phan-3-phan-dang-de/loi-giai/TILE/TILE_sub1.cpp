// TILE - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 13: code c++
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

    vector<ll> f(n + 1);
    f[0] = 1;

    for (int i = 1; i <= n; i++) {
        f[i] = a % MOD * f[i - 1] % MOD;

        if (i >= 2)
            f[i] = (f[i] + b % MOD * f[i - 2]) % MOD;

        if (i >= 3)
            f[i] = (f[i] + c % MOD * f[i - 3]) % MOD;
    }

    cout << f[n] << '\n';
    return 0;
}
