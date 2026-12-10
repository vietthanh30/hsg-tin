// TANGDOAN - code trong "Cẩm nang thuật toán" (Phần 2, 05-doan-con), bỏ freopen
#include<bits/stdc++.h>
using namespace std;
#define ll long long
ll n,a[100005],b[100005],f[100005],p,q,x,y;
void nhap(){
    cin>>n;
    for(ll i=1;i<=n;i++) cin>>a[i];
}

void giai(){
    cin>>p;
    for(ll i=1;i<=p;i++){
        cin>>x>>y;
        b[x]++;b[y+1]--;
    }
    for(int i=1;i<=n;i++) b[i]=b[i]+b[i-1];
    for(int i=1;i<=n;i++) a[i]=a[i]+b[i];
    f[0]=0;
    for(ll i=1;i<=n;i++) f[i]=f[i-1]+a[i];
    cin>>q;
    for(ll i=1;i<=q;i++){
        cin>>x>>y;
        cout<<f[y]-f[x-1]<<endl;
    }
}

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    nhap();
    giai();
}
