// DAYVONG - code trong "Cẩm nang thuật toán" (Phần 2, 05-doan-con), bỏ freopen
#include <bits/stdc++.h>
using namespace std;

int n, a[200005],k;
long long s[1000005], maxx;
void nhap()
{
    cin>>n>>k;
    for(int i=1;i<=n;i++)
          cin>>a[i];
    for(int i=1;i<=n;i++) a[n+i]=a[i];
}
void giai()
{
     //tinh s[1]
     for(int i=1;i<=k;i++)
          s[1]=s[1]+a[i];
     //tinh s[2], s[3], ..., s[n]
     for(int i=2;i<=n;i++)
          s[i]=s[i-1]-a[i-1]+a[i+(k-1)];
     //tim maxx
     maxx=s[1];
     for(int i=2;i<=n;i++)
          if(s[i]>maxx) maxx=s[i];
     cout<<maxx;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    nhap();
    giai();
}
