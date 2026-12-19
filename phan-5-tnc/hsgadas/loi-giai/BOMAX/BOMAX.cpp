#include <bits/stdc++.h>
using namespace std;

#define ll long long
const int N = 1e5 + 5;
ll a[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    for (int i = 1; i <= n; i++)
        cin >> a[i];

    // Cửa sổ 3 phần tử kết thúc tại i: thêm a[i], bỏ a[i - 3]
    ll s = a[1] + a[2] + a[3];
    ll ans = s;
    int cuoi = 3;
    for (int i = 4; i <= n; i++) {
        s += a[i] - a[i - 3];
        if (s > ans) {
            ans = s;
            cuoi = i;
        }
    }

    cout << ans << '\n' << cuoi - 2 << ' ' << cuoi << '\n';
    return 0;
}
