#include <bits/stdc++.h>
using namespace std;

#define ll long long

const int N = 100005;

ll s[N], e[N], v[N], sv[N], pre[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    ll m;
    cin >> n >> m;

    // v[i] = điểm nhận được ở lần nâng cấp đầu tiên của kỹ năng i
    for (int i = 1; i <= n; i++) {
        cin >> s[i] >> e[i];
        v[i] = s[i] + e[i];
        sv[i] = v[i];
    }

    sort(sv + 1, sv + n + 1, greater<ll>());

    for (int i = 1; i <= n; i++)
        pre[i] = pre[i - 1] + sv[i];

    ll ans = 0;

    // Cố định j là kỹ năng được nâng cấp lặp lại; các lượt còn lại dùng cho
    // lần nâng cấp đầu của các kỹ năng khác có v > e[j] (lấy những v lớn nhất)
    for (int j = 1; j <= n; j++) {
        ll c = lower_bound(sv + 1, sv + n + 1, e[j], greater<ll>()) - (sv + 1);
        ll k = min(c - 1, m - 1);

        ll vt = lower_bound(sv + 1, sv + n + 1, v[j], greater<ll>()) - (sv + 1);
        ll khac;

        if (vt < k + 1)
            khac = pre[k + 1] - v[j];
        else
            khac = pre[k];

        ll tong = v[j] + (m - 1 - k) * e[j] + khac;
        ans = max(ans, tong);
    }

    cout << ans << '\n';
    return 0;
}
