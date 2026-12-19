#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    // Đoạn (l, r) có tổng 0 khi hai tổng tiền tố s[l - 1] và s[r] bằng nhau
    map<ll, int> cnt;
    cnt[0] = 1;
    ll s = 0, ans = 0;
    for (int i = 1; i <= n; i++) {
        ll x;
        cin >> x;
        s += x;
        ans += cnt[s];
        cnt[s]++;
    }

    cout << ans << '\n';
    return 0;
}
