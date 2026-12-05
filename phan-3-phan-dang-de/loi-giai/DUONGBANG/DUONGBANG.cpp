// DUONGBANG - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 234: Code c++
#include <bits/stdc++.h>
#define maxn 100005
using namespace std;

int a[505][505];
long long f[505][505];    // sửa: bản gốc dùng int, tổng chi phí tới 500*500*2*10^4 = 5*10^9 tràn int
int n,m,r,d,h;

void taof(){
    for(int i=1;i<=m;i++)
        for(int j=1;j<=n;j++)
            f[i][j]=f[i-1][j]+f[i][j-1]-f[i-1][j-1]+a[i][j];
}

void xuli(){
    long long mi=LLONG_MAX,s=0;    // sửa: bản gốc khởi tạo 1e9, nhỏ hơn chi phí có thể có
    int x1,x2,y1,y2;
    for(int x1=1;x1<=m-d+1;x1++){
        for(int y1=1;y1<=n-r+1;y1++){
            x2=x1+d-1;
            y2=y1+r-1;
            s=f[x2][y2]-f[x1-1][y2]-f[x2][y1-1]+f[x1-1][y1-1];
            if(s<mi) mi=s;
        }
    }
    for(int x1=1;x1<=m-r+1;x1++){
        for(int y1=1;y1<=n-d+1;y1++){
            x2=x1+r-1;
            y2=y1+d-1;
            s=f[x2][y2]-f[x1-1][y2]-f[x2][y1-1]+f[x1-1][y1-1];
            if(s<mi) mi=s;
        }
    }
    if(mi==LLONG_MAX) cout<<-1;    // sửa: không xây được đường băng thì in -1
    else cout<<mi;
}

int main()
{
    ios_base::sync_with_stdio(0);
  //  freopen("a.inp", "r", stdin);
  //  freopen("a.out", "w", stdout);
    cin>>m>>n;
    cin>>d>>r>>h;
    for(int i=1;i<=m;i++)
        for(int j=1;j<=n;j++){
            cin>>a[i][j];
            a[i][j]=abs(h-a[i][j]);
        }
  //  for(int i=1;i<=m;i++){
  //      for(int j=1;j<=n;j++){
  //          cout<<a[i][j]<<' ';
  //      }
  //      cout<<endl;
  //  }
    taof();
    xuli();

}
