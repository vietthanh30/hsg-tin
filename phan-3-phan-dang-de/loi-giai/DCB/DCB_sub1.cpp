// DCB - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 191: Code C++, 40% điểm
#include <bits/stdc++.h>
using namespace std;
#define ll long long

int a[100000],b[100000],n;
long long s[100000];    // sửa: bản gốc dùng int, tổng tiền tố tới 50*10^9 tràn int

void nhap()
{
    cin>>n;
    for(int i=1;i<=n;i++) cin>>a[i];
}

void giai()
{
    s[0]=0;
    for(int i=1;i<=n;i++) s[i]=s[i-1]+a[i];

    for(int i=1;i<=n;i++)
    {
        for(int j=0;j<i;j++)
        {
            if(s[j]==s[i])
            {
                for(int k=j+1;k<=i;k++) b[k]++;
            }
        }
    }
    for(int i=1;i<=n;i++) cout<<b[i]<<" ";
}

int main()
{
    // freopen("dcb.inp","r",stdin);
    // freopen("dcb.out","w",stdout);
    nhap();
    giai();
}
