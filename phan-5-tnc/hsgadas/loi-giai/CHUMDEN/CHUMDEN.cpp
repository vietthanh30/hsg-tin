#include <bits/stdc++.h>
using namespace std;

#define ll long long
const int N = 1e6 + 5;
int cnt[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    // s: số chùm lẻ trong a[1..i], cnt[v]: số tổng tiền tố đã gặp bằng v
    cnt[0] = 1;
    int s = 0;
    ll ans = 0;
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        s += x % 2;
        if (s >= k)
            ans += cnt[s - k];
        cnt[s]++;
    }

    cout << ans << '\n';
    return 0;
}
