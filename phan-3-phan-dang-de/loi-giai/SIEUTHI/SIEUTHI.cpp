// SIEUTHI - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 231: code c++
#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define fast ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);

ll a[1004], s=0, k, t, n;
void nhap()
{
   cin >> n >> k;
   for(int i=1; i<=n; i++)
   {
       cin >> a[i];
       s=s+a[i];
   }
   t=n%k;

}
void xuli()
{
    sort(a+1, a+1+n, greater<int>());
   for(int i=k; i<=n; i=i+k)
   {

       s=s-a[i];
   }
   cout << s;
}

int main()
{

   fast;
   // freopen("sieuthi.inp","r",stdin);
   // freopen("sieuthi.out","w",stdout);
   nhap();
   xuli();
}
