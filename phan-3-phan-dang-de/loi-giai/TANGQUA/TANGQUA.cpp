// TANGQUA - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 222: Code c++
#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define maxn 1000005

int i , j , n , m , k;
int a[maxn];
int d[maxn];

void nhap()
{
    cin >> n;
    for(int i=1;i<=n;i++) cin>>a[i];
}

void xuli()
{
    for(int i=1;i<=n;i++)
        if(a[i]>=0) d[a[i]]++;
    ll ans = 0;
    for(int i=1;i<=n;i++)
        if( a[i] < 0 ) ans += d[-a[i]];
    ans += d[0] * (d[0] - 1) / 2;
    cout << ans << endl;
}

int main()
{
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    // freopen("tangqua.inp","r",stdin);
    // freopen("tangqua.out","w",stdout);
        nhap();
        xuli();
}
