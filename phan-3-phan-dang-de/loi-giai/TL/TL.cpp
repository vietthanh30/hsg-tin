// TL - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 143: code c++
#include <bits/stdc++.h>
#define ll long long
using namespace std;

struct tranh{
    ll a,b;
};

const int maxN=1e6+9;
ll n,pre[maxN],maxx[maxN];
tranh x[maxN];

bool cmp(tranh u, tranh v){
    return u.a<v.a;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
   // freopen("b.INP","r",stdin);
  //  freopen("b.OUT","w",stdout);
    cin>>n;
    for(int i=1; i<=n; i++)cin>>x[i].a>>x[i].b;
    sort(x+1,x+n+1,cmp);
    pre[0]=0;
    for(int i=1;i<=n;i++) pre[i]=pre[i-1]+x[i].b;
    maxx[1] = x[1].a - pre[0];
    for(int i=2;i<=n;i++) maxx[i] = max(maxx[i-1],x[i].a - pre[i-1]);
    ll res =0;
    for(int i=1;i<=n;i++){
        res = max(res, (pre[i] - x[i].a) + maxx[i]);
    }
    cout<<res;
}
