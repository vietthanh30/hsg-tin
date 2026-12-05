// MAXPRO1 - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 178: Code C mẫu
#include<bits/stdc++.h>
using namespace std;
#define ll long long
ll m;
ll a[3];

void nhap()
{
    for(int i=0;i<3;i++)
        scanf("%lld",&a[i]);
    scanf("%lld",&m);
}
ll nhan(ll x,ll y)
{
    if(!y) return 0;
    if(y==1) return x%m;
    ll res = nhan(x,y/2);
    res = (res*2)%m;
    if(y%2==1) res = (res + x)%m;
    return res;
}
void xuli()
{
    sort(a,a+3);
    if(a[1]>=0) printf("%lld",nhan(a[1],a[2]));
    else printf("%lld",nhan(-a[0],-a[1]));
}

int main()
{
    // freopen("maxpro.inp","r",stdin);
    // freopen("maxpro.out","w",stdout);
    nhap();
    xuli();
}
