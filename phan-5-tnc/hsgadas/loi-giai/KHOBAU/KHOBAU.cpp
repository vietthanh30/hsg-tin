#include <bits/stdc++.h>
using namespace std;

const int N = 2e4 + 5;
int h[N], b[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; i++) {
        cin >> h[i];
        b[i] = h[i];
    }

    // Sắp xếp rồi trượt cửa sổ [l, r] có b[r] - b[l] <= k
    sort(b + 1, b + n + 1);
    int ans = 0, thap = 0, l = 1;
    for (int r = 1; r <= n; r++) {
        while (b[r] - b[l] > k)
            l++;
        if (r - l + 1 > ans) {
            ans = r - l + 1;
            thap = b[l];
        }
    }

    // In các cây có chiều cao trong đoạn [thap, thap + k] theo thứ tự ban đầu
    cout << ans << '\n';
    for (int i = 1; i <= n; i++)
        if (h[i] >= thap && h[i] - thap <= k)
            cout << h[i] << ' ';
    cout << '\n';
    return 0;
}
