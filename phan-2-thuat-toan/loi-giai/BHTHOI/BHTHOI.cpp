// BHTHOI - code trong "Cẩm nang thuật toán" (Phần 2, 06-bang-con), bỏ freopen
#include<bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef double db;
const int N = 3e3 + 3;

int n,m;
ll a[1005][1005],b[1005][1005],f[1005][1005]; // sửa: bảng xoay cần chỉ số tới 2n = 1000
void nhap(){
    cin >> n;
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++) cin>>a[i][j];

}

void tinhf(int m, int n){
    for(int i=0;i<=m;i++) f[i][0]=0;
    for(int j=0;j<=n;j++) f[0][j]=0;
    for(int i=1;i<=m;i++)
          for(int j=1;j<=n;j++)
            f[i][j]=f[i-1][j]+f[i][j-1]-f[i-1][j-1]+b[i][j];
}

ll tinhtong(int x1,int y1,int x2,int y2){
    ll s;
    s=f[x2][y2]-f[x1-1][y2]-f[x2][y1-1]+f[x1-1][y1-1];
    return s;
}


void giai(){
    int u,v;
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++){
            u = i - j + n;
            v = i + j;
            b[u][v] = a[i][j];
        }
  /*  for(int i=1;i<=2*n;i++){
        for(int j=1;j<=2*n;j++){
            cout<<b[i][j]<<' ';
        }
        cout<<endl;
    }*/
    tinhf(2*n,2*n);
    int x,y,k,u1,v1,u2,v2;
    ll s; // sửa: tổng vượt int
    cin>>m;
    while(m--){
        cin>>x>>y>>k;
        u = x - y + n;
        v = x + y;
        u1 = u - k;v1 = v - k;
        u2 = u + k;v2 = v + k;
        s = tinhtong(u1,v1,u2,v2);
        cout<<s<<endl;
    }

}

int main(){
  //  freopen("a.inp","r",stdin);
  //  freopen("a.out","w",stdout);
    ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    nhap();
    giai();
}
