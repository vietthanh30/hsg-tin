#include <bits/stdc++.h>
using namespace std;

#define ll long long
const int N = 1e4 + 5;
int a[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    sort(a + 1, a + n + 1);

    // Cố định phiếu giữa k, hai con trỏ i sang trái, j sang phải tìm a[i] + a[j] = 2 * a[k]
    ll ans = 0;
    for (int k = 2; k < n; k++) {
        int i = k - 1, j = k + 1;
        while (i >= 1 && j <= n) {
            int s = a[i] + a[j];
            if (s == 2 * a[k]) {
                ans++;
                i--;
                j++;
            } else if (s > 2 * a[k])
                i--;
            else
                j++;
        }
    }

    cout << ans << '\n';
    return 0;
}
