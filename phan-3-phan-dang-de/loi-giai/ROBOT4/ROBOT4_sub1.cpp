// ROBOT4 - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 126: Code sub1
#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int N = 1e3 + 3;
const int M = 1e5 + 5;


int n, m, q, k, a[N][N], dp[303][303][303], sub3[N][N];

void nhap(){
    cin >> n >> m >> q >> k;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j) cin >> a[i][j];
}


void sub1(){
    map<int,int> mp;
    for (int i = 1; i <= n; ++i) mp[a[i][1] % k]++;
    while (q--){
        int x;
        cin >> x;
        cout << mp[x] << endl;
    }
    return;
}

signed main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
 //   freopen("a.inp","r",stdin);
 //   freopen("a.out","w",stdout);
    nhap();
    if(m==1) sub1();
  //  solve();
    return 0;
}
