// SQRT - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 8: code c++
#include <bits/stdc++.h>
using namespace std;

#define ll long long

bool sq(ll x) {
    ll r = sqrtl((long double)x);

    while ((r + 1) * (r + 1) <= x)
        r++;

    while (r * r > x)
        r--;

    return r * r == x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    int ans = 0;

    while (n--) {
        ll x;
        cin >> x;

        if (sq(x))
            ans++;
    }

    cout << ans << '\n';
    return 0;
}
