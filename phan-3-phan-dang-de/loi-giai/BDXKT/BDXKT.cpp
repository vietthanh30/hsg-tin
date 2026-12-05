// BDXKT - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 232: Code c++
#include <bits/stdc++.h>
#define maxn 100005
using namespace std;

string a[105],s;
int n,d,k,ma,co;


int main()
{
     ios_base::sync_with_stdio(0);
   // freopen("a.inp", "r", stdin);
  //  freopen("a.out", "w", stdout);

    cin>>n;
    for(int i=1;i<=n;i++) cin>>a[i];
    cin>>s;
    d=s.size();
    for(int j=0;j<d;j++){
        co=0;
        for(int i=1;i<=n;i++){
            if(a[i][j]==s[j]) co=1;
        }
        if(co==0){
            cout<<-1;return 0;
        }
    }
    for(int i=1;i<=n;i++){
        k=0;
        for(int j=0;j<d;j++){
            if(a[i][j]==s[j]) k++;
        }
        if(k>ma) ma=k;
    }
    cout<<d-ma;

}
