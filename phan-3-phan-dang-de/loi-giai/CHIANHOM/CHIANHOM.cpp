#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    ll h;
    cin >> n >> h;

    vector<ll> a(n);

    for (int i = 0; i < n; i++)
        cin >> a[i];

    sort(a.begin(), a.end());

    int ans = 0;
    int i = 0;

    // Mở nhóm mới tại số nhỏ nhất chưa có nhóm, nhận mọi số <= số đó + h
    while (i < n) {
        ans++;
        ll dau = a[i];

        while (i < n && a[i] - dau <= h)
            i++;
    }

    cout << ans << '\n';
    return 0;
}
