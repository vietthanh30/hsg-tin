// LINEGAME - code trong "Cẩm nang thuật toán" (Phần 2, 10-quy-hoach-dong), bỏ freopen
#include<bits/stdc++.h>
using namespace std;
int n,a[1000005];
long long f[1000005],g[1000005],s;

void giai(){
     f[0]=0;g[0]=0;
     for(int i=1;i<=n;i++){
          f[i]=max(f[i-1],g[i-1]+a[i]);
          g[i]=max(g[i-1],f[i-1]-a[i]);
     }
     s=max(f[n],g[n]);
     cout<<s;
}

int main(){
     cin>>n;
     for(int i=1;i<=n;i++) cin>>a[i];
     giai();
}
