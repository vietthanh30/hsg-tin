// SQRT - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 6: code c++
#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    int ans = 0;

    while (n--) {
        ll x;
        cin >> x;

        for (ll k = 1; k * k <= x; k++) {
            if (k * k == x) {
                ans++;
                break;
            }
        }
    }

    cout << ans << '\n';
    return 0;
}
