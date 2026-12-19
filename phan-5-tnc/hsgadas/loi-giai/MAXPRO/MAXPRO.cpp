#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll a, b, c, m;
    cin >> a >> b >> c >> m;

    // Tích có thể tới 10^36 nên dùng __int128
    __int128 ans = max({(__int128)a * b, (__int128)b * c, (__int128)a * c});

    // Trong ba số luôn có hai số cùng dấu (hoặc có số 0) nên tích lớn nhất không âm
    cout << (ll)(ans % m) << '\n';
    return 0;
}
