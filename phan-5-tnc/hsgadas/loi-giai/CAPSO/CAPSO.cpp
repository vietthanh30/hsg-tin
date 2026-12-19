#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, s;
    cin >> n >> s;

    // cnt[x]: số phần tử bằng x đứng trước phần tử đang xét
    map<ll, int> cnt;
    ll ans = 0;
    for (int j = 1; j <= n; j++) {
        ll x;
        cin >> x;
        auto it = cnt.find(s - x);
        if (it != cnt.end())
            ans += it->second;
        cnt[x]++;
    }

    cout << ans << '\n';
    return 0;
}
