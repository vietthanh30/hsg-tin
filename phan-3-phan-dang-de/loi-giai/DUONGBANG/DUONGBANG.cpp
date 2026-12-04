#include <bits/stdc++.h>
using namespace std;

#define ll long long

const int N = 505;

int m, n;
ll f[N][N];
ll ans = LLONG_MAX;

// Tổng bảng con có góc dưới phải (i, j), kích thước h x w
ll tong(int i, int j, int h, int w) {
    return f[i][j] - f[i - h][j] - f[i][j - w] + f[i - h][j - w];
}

void thu(int h, int w) {
    for (int i = h; i <= m; i++)
        for (int j = w; j <= n; j++)
            ans = min(ans, tong(i, j, h, w));
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int d, r;
    ll h;
    cin >> m >> n >> d >> r >> h;

    // Tiền tố 2 chiều của chi phí |a[i][j] - h|
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            ll a;
            cin >> a;

            f[i][j] = f[i - 1][j] + f[i][j - 1] - f[i - 1][j - 1] + abs(a - h);
        }
    }

    // Đường băng có thể xoay dọc hoặc xoay ngang
    thu(d, r);
    thu(r, d);

    if (ans == LLONG_MAX)
        cout << -1 << '\n';
    else
        cout << ans << '\n';

    return 0;
}
