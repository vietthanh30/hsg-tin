// TH - code trong "Cẩm nang thuật toán" (Phần 2, 05-doan-con), bỏ freopen
#include <bits/stdc++.h>
using namespace std;

long long a[100005],f[100005],g[100005],n,q,s,x;
char c;

int main(){
    cin>>n>>q;
    for(int i=1;i<=n;i++) cin>>a[i];
    f[0] = 0;
    for(int i=1; i <= n;i++) f[i] = f[i-1] + a[i];
    g[n+1] = 0;
    for(int i=n; i >= 1; i--) g[i] = a[i] + g[i+1];
    for(int i=1;i <= q; i++){
        cin>>c>>x;
        s = 0;
        if(c == 'T')
            s = f[x];
        else
            s = g[x];
        cout<<s<<endl;
    }
}
