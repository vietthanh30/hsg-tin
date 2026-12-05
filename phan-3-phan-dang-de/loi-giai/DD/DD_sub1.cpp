// DD - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 145: code c++ sub1, 2
#include <bits/stdc++.h>
#define ll long long
using namespace std;

const int maxN=1e5+9;
int n,a[maxN];

void sub12()
{
    ll ans=0;
    for(int i=1; i<=n; i++)
    {
        int d[2005]={0};
        int maxi=-1,mini=INT_MAX;
        for(int j=i; j<=n; j++)
        {
            if(d[a[j]]==0) d[a[j]]++;
            else break;
            maxi=max(maxi,a[j]);
            mini=min(mini,a[j]);
            if(j-i==maxi-mini){
                ans++;
            }
        }
    }
    cout<<ans;
}
signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
   // freopen("dd.INP","r",stdin);
   // freopen("dd.OUT","w",stdout);
    cin>>n;
    for(int i=1; i<=n; i++)cin>>a[i];
    sub12();
}
