// PUZZLE - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 198: code mẫu
#include<bits/stdc++.h>
using namespace std;
#define ll long long



ll a[4],b[4],res=-1,c;

// sửa: bản gốc tính int(sqrt(...)): bình phương tổng cạnh tới 3.6*10^19 tràn long long, và ép kiểu int.
// Bản sửa tính phần nguyên căn(W^2 + H^2) bằng chặt nhị phân, so sánh (r - W)(r + W) <= H^2
// bằng phép chia để không tràn số (H là một cạnh nên H^2 <= 4*10^18).
bool khong_vuot(ll r, ll W, ll H){
    if(r==W) return true;
    return r+W <= H*H/(r-W);
}
ll duong_cheo(ll W, ll H){
    ll l=W, r=W+H;
    while(l<r){
        ll mid=l+(r-l+1)/2;
        if(khong_vuot(mid,W,H)) l=mid;
        else r=mid-1;
    }
    return l;
}
void xuat()
{
    for(int i=1;i<=3;i++)
        cout<<a[i]<<" "<<b[i]<<endl;
    cout<<c<<endl;
}
void check(ll x,ll y,ll z)
{
    ll c=-1;
    if(a[x]==a[y]+a[z]&&b[y]==b[z])
    {
        c=duong_cheo(b[x]+b[z],a[x]);    // sửa: bản gốc c=int(sqrt(a[x]*a[x]+(b[x]+b[z])*(b[x]+b[z])));
      //  xuat();

    }
    res=max(res,c);
}
int main ()
{
    // freopen("ghephinh.inp","r",stdin);
    // freopen("ghephinh.out","w",stdout);
    cin>>a[1]>>b[1];
    cin>>a[2]>>b[2];
    cin>>a[3]>>b[3];
    for(int i=1;i<=2;i++)
    {
        for(int j=1;j<=2;j++)
        {
            for(int k=1;k<=2;k++)
            {
                if(a[1]==a[2]&&a[2]==a[3])
                {
                    c=duong_cheo(b[1]+b[2]+b[3],a[1]);    // sửa: bản gốc c=int(sqrt(a[1]*a[1]+(b[1]+b[2]+b[3])*((b[1]+b[2]+b[3]))));
                //    xuat();
                    res=max(res,c);
                }
                else
                {
                    check(1,2,3);
                    check(2,1,3);
                    check(3,1,2);
                }
                swap(a[3],b[3]);
            }
            swap(a[2],b[2]);
        }
        swap(a[1],b[1]);
    }
    cout<<res;
}
