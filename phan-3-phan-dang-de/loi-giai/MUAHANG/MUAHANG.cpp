#include <bits/stdc++.h>
using namespace std;

#define ll long long

const int N = 100005;
const ll INF = 1e18;

int n, m;
int a[N];
ll t[N], dp[N];
vector<int> pos[N];    // pos[v] = các quầy bán sản phẩm v, tăng dần

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;

    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        pos[a[i]].push_back(i);
    }

    for (int i = 1; i <= n; i++)
        cin >> t[i];

    // dp[i] = thời gian nhỏ nhất để mua xong sản phẩm a[i] tại quầy i
    for (int i : pos[1])
        dp[i] = t[i];

    for (int v = 2; v <= m; v++) {
        vector<int> &P = pos[v - 1];
        vector<int> &C = pos[v];
        vector<ll> best(C.size(), INF);

        // Quầy trước ở bên trái: dp[j] + i - j, giữ min(dp[j] - j)
        ll mn = INF;
        int p = 0;

        for (int k = 0; k < (int)C.size(); k++) {
            while (p < (int)P.size() && P[p] < C[k]) {
                mn = min(mn, dp[P[p]] - P[p]);
                p++;
            }

            if (mn < INF)
                best[k] = min(best[k], C[k] + mn);
        }

        // Quầy trước ở bên phải: dp[j] + j - i, giữ min(dp[j] + j)
        mn = INF;
        p = P.size() - 1;

        for (int k = C.size() - 1; k >= 0; k--) {
            while (p >= 0 && P[p] > C[k]) {
                mn = min(mn, dp[P[p]] + P[p]);
                p--;
            }

            if (mn < INF)
                best[k] = min(best[k], mn - C[k]);
        }

        for (int k = 0; k < (int)C.size(); k++)
            dp[C[k]] = t[C[k]] + best[k];
    }

    ll ans = INF;

    for (int i : pos[m])
        ans = min(ans, dp[i]);

    cout << ans << '\n';
    return 0;
}
