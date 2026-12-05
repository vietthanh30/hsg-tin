// TPS - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 140: Code c++
#include<bits/stdc++.h>
using namespace std;
#define ll long long

int a[1005],n,k;



// sửa: bản gốc chỉ thử cắt vòng tròn tại trạm thu 1 và trạm thu 2 (dùng a[n+1] = a[1] + 10^6),
// sai khi cách cắt tốt nhất ở chỗ khác. Bản sửa thử cắt tại mọi trạm s, các trạm trước s
// được dời thêm 10^6 (đi hết một vòng). O(n^2) mỗi lần kiểm tra, n <= 1000.
bool check(ll x){
    for(int s=1;s<=n;s++){
        ll t = a[s] + x,d=1;
        for(int i=s+1;i<s+n;i++){
            ll v = (i<=n ? a[i] : a[i-n]+1000000);
            if(v>t+x){
                d++;
                t=v+x;
            }
        }
        if(d<=k) return true;
    }
    return false;
}

ll bs(ll l,ll r){
    ll res=0;
    while(l<=r){
        ll mid=(l+r)/2;
        if(check(mid)){
            res=mid;
            r = mid-1;
        }
        else{
            l = mid+1;
        }
    }
    return res;
}

int main(){
  //  freopen("b.inp","r",stdin);
  //  freopen("b.out","w",stdout);
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>a[i];
    }
    cin>>k;
    sort(a+1,a+1+n);
    a[n+1]=1e6+a[1];
    cout<<bs(0,1e6);    // sửa: bản gốc bs(1,1e6) nên không bao giờ in 0

}
