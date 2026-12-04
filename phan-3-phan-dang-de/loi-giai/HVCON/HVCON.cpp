#include <bits/stdc++.h>
using namespace std;

const int N = 1005;

int m, n, k;
int a[N][N], s[N][N];

// Có hình vuông k x k mà mọi ô >= v hay không
bool check(int v) {
    // s = tiền tố 2 chiều của các ô nhỏ hơn v
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++)
            s[i][j] = s[i - 1][j] + s[i][j - 1] - s[i - 1][j - 1] + (a[i][j] < v);

    for (int i = k; i <= m; i++)
        for (int j = k; j <= n; j++)
            if (s[i][j] - s[i - k][j] - s[i][j - k] + s[i - k][j - k] == 0)
                return true;

    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> m >> n >> k;

    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++)
            cin >> a[i][j];

    // Tìm v lớn nhất thỏa mãn
    int l = 0, r = 1000000;

    while (l < r) {
        int mid = (l + r + 1) / 2;

        if (check(mid))
            l = mid;
        else
            r = mid - 1;
    }

    cout << l << '\n';
    return 0;
}
