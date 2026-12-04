#include <bits/stdc++.h>
using namespace std;

#define ll long long

const int N = 500005;

pair<ll, ll> a[N];    // (kích thước, giá trị)

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    for (int i = 1; i <= n; i++)
        cin >> a[i].first >> a[i].second;

    sort(a + 1, a + n + 1);

    // H(i, j) = (pre[j] - a[j]) + (a[i] - pre[i - 1]), giữ max của phần sau khi duyệt j
    ll pre = 0;
    ll maxx = LLONG_MIN;
    ll ans = LLONG_MIN;

    for (int j = 1; j <= n; j++) {
        maxx = max(maxx, a[j].first - pre);
        pre += a[j].second;
        ans = max(ans, pre - a[j].first + maxx);
    }

    cout << ans << '\n';
    return 0;
}
