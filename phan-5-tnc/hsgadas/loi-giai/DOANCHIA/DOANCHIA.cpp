#include <bits/stdc++.h>
using namespace std;

#define ll long long
const int N = 1e5 + 5;
int a[N];
ll cnt[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    for (int i = 1; i <= n; i++)
        cin >> a[i];

    // Tổng a[i..r] chia hết cho n khi hai tổng tiền tố s[i - 1] và s[r] có cùng số dư khi chia cho n
    // cnt[d]: số tổng tiền tố đã gặp có số dư d (s[0] = 0)
    cnt[0] = 1;
    ll s = 0, ans = 0;
    for (int r = 1; r <= n; r++) {
        s = ((s + a[r]) % n + n) % n;
        ans += cnt[s];
        cnt[s]++;
    }

    cout << ans << '\n';
    return 0;
}
