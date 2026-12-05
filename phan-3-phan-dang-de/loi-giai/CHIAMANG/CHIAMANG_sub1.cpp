// CHIAMANG - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 153: code vét (50/100)
#include<bits/stdc++.h>
using namespace std;
#define ll long long

int a[100000],b[100000],s[100000],n;

void nhap()
{
    cin>>n;
    for(int i=1;i<=n;i++) cin>>a[i];
}

void giai()
{
    s[0]=0;
    for(int i=1;i<=n;i++) s[i]=s[i-1]+a[i];
    int res=0;
    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=i;j++)
        {
            int x=0;
            for(int k=j;k<=i;k++){
                if(s[k]-s[j-1]==0&&s[i]-s[k-1]==0) x=1;
            }
            res=res+x;

        }
    }

    cout<<res;
}

int main ()
{
  // freopen("dcb.inp","r",stdin);
 //  freopen("dcb.out","w",stdout);
   nhap();
   giai();
}
