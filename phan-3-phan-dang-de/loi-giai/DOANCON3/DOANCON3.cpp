// DOANCON3 - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 116: code sub3
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const ll maxN = 1e5 + 5;
const ll INF = 1e18;

ll n, a[maxN], dp[maxN][5], last[maxN][5];
                // max val khi chon j doan
                // khi chon j doan co last max
ll Solve(){
    for (ll i = 0; i <= n; ++i){
        dp[i][0] = 0;
        dp[i][1] = dp[i][2] = dp[i][3] = -INF;
        last[i][1] = last[i][2] = last[i][3] = -INF;
    }
    for (ll k = 1; k <= 3; ++k)
        for (ll i = 1; i <= n; ++i){
            if (i == 1)
                last[i][k] = dp[i - 1][k - 1] + a[i];
            else
                last[i][k] = max(last[i - 1][k] + a[i], // noi tiep
                                 dp[i - 1][k - 1] + a[i]); // doan moi
            dp[i][k] = max(dp[i - 1][k], last[i][k]);
        }
    return dp[n][3];
}

void input(){
    cin >> n;
    for (ll i = 1; i <= n; ++i)
        cin >> a[i];
    cout << Solve();
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    input();
    return 0;
}
