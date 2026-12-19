#include <bits/stdc++.h>
using namespace std;

#define ll long long
const int N = 1e5 + 5;
int a[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; i++)
        cin >> a[i];

    // Sắp xếp giảm dần, cộng K phần tử đầu
    sort(a + 1, a + n + 1, greater<int>());
    ll ans = 0;
    for (int i = 1; i <= k; i++)
        ans += a[i];

    cout << ans << '\n';
    return 0;
}
