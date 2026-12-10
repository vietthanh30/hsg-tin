// TANGBANG - code trong "Cẩm nang thuật toán" (Phần 2, 06-bang-con), bỏ freopen
#include <bits/stdc++.h>
#define ll long long

using namespace std;

int m,n,q,a1,b1,a2,b2;
int a[1005][1005], c[1005][1005];

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>m>>n>>q;
    for(int i=1;i<=q;i++){
        cin>>a1>>b1>>a2>>b2;
        c[a1][b1]++;
        c[a1][b2+1]--;
        c[a2+1][b1]--;
        c[a2+1][b2+1]++;
    }
    for(int i=1;i<=m;i++)
        for(int j=1;j<=n;j++)
            c[i][j]+=c[i-1][j] + c[i][j-1] - c[i-1][j-1];
    int maxx=0;
    for(int i=1;i<=m;i++)
        for(int j=1;j<=n;j++)
            if(c[i][j]>maxx) maxx = c[i][j];
    cout<<maxx;
}
