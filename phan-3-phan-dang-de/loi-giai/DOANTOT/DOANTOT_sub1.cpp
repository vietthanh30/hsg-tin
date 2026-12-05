// DOANTOT - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 134: Code sub1
#include<bits/stdc++.h>
using namespace std;

const int mode = 1e9+7;
const int N = 2e5 + 3;


int n, a[N];
map<int, int> mp;


void solve(){
    cin >> n;
    for (int i = 1; i <= n; ++i){
        int l, r;
        cin >> l >> r;
        mp[l]++;
        int ans = 1;
        for (auto it: mp) ans = (ans * it.second) % mode;
        cout << ans << endl;
    }
}

signed main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    solve();
    return 0;
}
