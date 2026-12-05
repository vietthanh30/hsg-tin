// GROBOT - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 201: code c mẫu
#include <bits/stdc++.h>
using namespace std;
#define ll long long

long long n,maxx;
int d[int(1e6)+5];    // sửa: bản gốc 10^6 phần tử, vòng xoá d[i] với i = maxx = 10^6 ghi ra ngoài mảng

void pt_tsnt(int n)
{
    int i=2;
    while(i<=int(sqrt(n)))
    {
        if(n%i==0) d[i]++;
        while (n % i == 0)
        {
            n=n/i;

        }
        i++;
    }
    if(n>1) d[n]++;
}

void giai()
{
    ll x, so0=0;
    cin>>n;
    for(int i=1;i<=n;i++)
    {
        cin>>x;
        x=abs(x);
        if(x==0) so0++;    // sửa: bạn đứng ở vị trí 0 luôn được quà
        if(x>maxx) maxx=x;
        pt_tsnt(x);
    }
  // for(int i=1;i<=maxx;i++)
  //  cout<<i<<" "<<d[i]<<endl;
    ll ma=0;
    for(int i=1;i<=maxx;i++)
    {
        if(d[i]>ma) ma=d[i];
    }
    cout<<ma+so0<<endl;
    for(int i=1;i<=maxx;i++) d[i]=0;
}
int main()
{
     ios_base::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    // freopen("grobot.inp","r",stdin);
    // freopen("grobot.out","w",stdout);
    ll t;
    cin>>t;
    for(int i=1;i<=t;i++) giai();
}
