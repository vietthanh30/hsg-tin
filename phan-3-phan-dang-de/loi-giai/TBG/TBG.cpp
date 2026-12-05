// TBG - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 167: Code C++
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll x, y, z;
void nhap()
{
    cin>>x>>y>>z;
}

bool check(ll m)
{
   ll s=m*y;
   for(int i=1;i<=z;i++){
     //   cout<<s<<endl;
        s=s+y-x;
        if(s<0) return false;
   }
   return true;
}

ll tknp(ll l,ll r)
{
    ll k=0,mid;
    while(l<=r)
    {
       // cout<<l<<" "<<r<<" "<<mid<<endl;
        mid=(l+r)/2;
     //   cout<<l<<" "<<r<<" "<<mid<<endl;
        if(check(mid)==true)
        {
            k=mid;
            r=mid-1;
        }
        else
            l=mid+1;
    }
    return k;
}



void giai()
{
    ll k=tknp(1,z*x/y);
    cout<<k;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
//    freopen("b.inp","r",stdin);
 //   freopen("b.out","w",stdout);
    nhap();
    giai();
}
