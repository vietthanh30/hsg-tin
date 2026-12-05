// ROBOT4 - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 129: Code sub3
#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int N = 1e3 + 3;
const int M = 1e5 + 5;


int x,n, m, q, k, a[N][N], dp[303][303][303], dpp[N][N];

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

void sub2(){
    while (q--){
        cin >> x;
        memset(dpp, 0, sizeof dpp);
        for (int i = 1; i <= n; ++i){
            for (int j = 1; j <= m; ++j){
                    dpp[i][j] += max({dpp[i-1][j-1], dpp[i-1][j], dpp[i][j-1]});
                if (a[i][j] % k == x) dpp[i][j]++;
               // cout<<dpp[i][j]<<' ';
            }
          //  cout<<endl;
        }
        cout << dpp[n][m] << endl;
    }
}

void sub3(){
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j) dp[i][j][a[i][j] % k]=1;

    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            for (int K = 0; K < k; ++K)
                    dp[i][j][K] += max({dp[i - 1][j - 1][K], dp[i][j - 1][K], dp[i - 1][j][K]});

    while (q--){
        cin >> x;
        cout << dp[n][m][x] << endl;
    }
    return;
}


signed main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
  //  freopen("a.inp","r",stdin);
 //       freopen("a.out","w",stdout);
    nhap();
    if(m==1) sub1();
    else
        if(m==2) sub2();
        else
            if(n<=300&&m<=300&&k<300) sub3();
    return 0;
}
