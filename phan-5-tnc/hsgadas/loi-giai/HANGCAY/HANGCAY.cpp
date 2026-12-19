#include <bits/stdc++.h>
using namespace std;

const int N = 2005;
int d[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    // Mảng hiệu: vòi nước tưới đoạn [l, r] thì d[l] tăng 1, d[r + 1] giảm 1
    for (int i = 1; i <= m; i++) {
        int x, r;
        cin >> x >> r;
        d[max(1, x - r)]++;
        d[min(n, x + r) + 1]--;
    }

    // Cộng dồn d được số vòi tưới tới cây i
    int voi = 0, ans = 0;
    for (int i = 1; i <= n; i++) {
        voi += d[i];
        if (voi > 0)
            ans++;
    }

    cout << ans << '\n';
    return 0;
}
