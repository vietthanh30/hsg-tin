// DELROW - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 182: code C++ mẫu
#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int mm = 5e3+5, mod = 1e9+7;
int n,m;
char a[mm][mm];
string s[mm];

void nhap()
{
    string x;
    cin>>n>>m;
    for(int i=1;i<=n;i++)
    {
        cin>>x;x=" "+x;
        for(int j=1;j<=m;j++)
            s[j]=x[j]+s[j];

    }
}
void xuli()
{
    int re=0,j;
  //  for(int i=1;i<=m;i++)          // sửa: bản gốc còn để các dòng in thử, làm sai kết quả
  //     cout<<s[i]<<endl;
    sort(s+1,s+m+1);
 //  cout<<endl;
  //   for(int i=1;i<=m;i++)
  //     cout<<s[i]<<endl;
    for(int i=1;i<m;i++)
    {
        for(j=0;j<n;j++)
            if(s[i][j]!=s[i+1][j]) break;
     //   cout<<j<<endl;
        re=max(re,j);
    }
    cout<<n-re-1<<endl;
  //  cout<<(n-re+1);
}

int main()
{
  // freopen("delrow.inp","r",stdin);
  // freopen("delrow.out","w",stdout);
    nhap();
  xuli();
}
