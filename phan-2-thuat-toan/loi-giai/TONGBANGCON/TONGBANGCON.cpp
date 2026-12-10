// TONGBANGCON - tự viết (code sách quá thời gian)
#include <bits/stdc++.h>
using namespace std;

#define ll long long

const int N = 1005;

ll f[N][N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, n;
    cin >> m >> n;

    // Tổng tiền tố 2 chiều
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++) {
            ll x;
            cin >> x;
            f[i][j] = f[i - 1][j] + f[i][j - 1] - f[i - 1][j - 1] + x;
        }

    // Trả lời truy vấn
    int k;
    cin >> k;
    while (k--) {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        cout << f[x2][y2] - f[x1 - 1][y2] - f[x2][y1 - 1] + f[x1 - 1][y1 - 1] << '\n';
    }

    return 0;
}
