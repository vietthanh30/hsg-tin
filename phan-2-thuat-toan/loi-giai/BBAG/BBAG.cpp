// BBAG - code trong "Cẩm nang thuật toán" (Phần 2, 10-quy-hoach-dong), bỏ freopen
#include <bits/stdc++.h>
#define task "bbag"
using namespace std;

int n,m,w[2001],v[2001],f[2001][2001];
vector<int> ans;

void nhap(){
     cin >> n >> m;
    for(int i = 1;i <= n;++i)cin>>w[i]>>v[i];
}


void truy(int n,int m){
    int res[5000],d=0;
    while(f[n][m]>0){
        if(f[n-1][m]!=f[n][m]){
            d++;res[d]=n;
            m=m-w[n];
        }
        n--;
    }
    cout<<d<<endl;
    for(int i=d;i>=1;i--) cout<<res[i]<<" "; // sửa: in chỉ số tăng dần như ví dụ
}

void xuly(){
    for(int i=0;i<=m;i++) f[0][i] = 0;
    for(int i = 1;i <= n;++i){
        for(int j = 1;j <= m;++j){
            if(j>=w[i]) f[i][j]=max(f[i-1][j],f[i-1][j-w[i]]+v[i]);
            else f[i][j]=f[i-1][j];
        }
    }
    cout<<f[n][m]<<endl;
    truy(n,m);
}

int main(){
     ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
     nhap();
     xuly();
}
