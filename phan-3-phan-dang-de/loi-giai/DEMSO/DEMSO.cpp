// DEMSO - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 229: Code c++
#include <bits/stdc++.h>
#define maxn 100005
using namespace std;

int p[100005],n,d,k;

void sang(int maxx){
    for(int i=1;i<=maxx;i++){
        for(int j=i;j<=maxx;j=j+i) p[j]++;
    }
}
int main()
{
    ios_base::sync_with_stdio(0);
   // freopen("a.inp", "r", stdin);
  //  freopen("a.out", "w", stdout);

    cin>>n>>k;
    sang(n);
    for(int i=1;i<=n;i++){
        if(p[i]==k) d++;
    }
    cout<<d;
}
