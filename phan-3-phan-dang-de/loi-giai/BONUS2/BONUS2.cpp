// BONUS2 - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 159: Code C++ mẫu
#include <bits/stdc++.h>
using namespace std;
#define ll long long

ll a[1100000],b[1100000];
unordered_map<ll,ll>f;

int main() {
  //  freopen("b.inp","r",stdin);
  //  freopen("b.out","w",stdout);
     ios_base::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
      int n,k;
      cin >> n >> k;
      for (int i = 1; i <= k; i++) {
          ll x;
          cin >> a[i] >> b[i] >> x;
          f[(a[i]-1) * n + b[i]] = x;
      }
      int moveX[] = {-2,-1,-2,-1,2,1,2,1};
      int moveY[] = {-1,-2,1,2,1,2,-1,-2};
      ll ans = 0;
      for (int i = 1; i <= k; i++) {
          for (int j = 0; j < 8; j++) {
              ll x = a[i] + moveX[j];
              ll y = b[i] + moveY[j];
              if (x > 0 && x <= n && y > 0 && y <= n && f[(x-1) * n + y] == 0) {
                  ll s = 0;
                  for (int z = 0; z < 8; z++)  {
                      ll x1 = x + moveX[z];
                      ll y1 = y + moveY[z];
                      if (x1 > 0 && x1 <= n && y1 > 0 && y1 <= n)
                          s += f[(x + moveX[z]-1) * n + y + moveY[z]];

                  }
                  if(s>ans){
                      ans=s;
                  }
              }
          }
      }
      cout << ans << endl;
      return 0;
}
