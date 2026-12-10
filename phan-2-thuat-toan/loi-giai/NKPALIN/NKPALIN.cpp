// NKPALIN - code trong "Cẩm nang thuật toán" (Phần 2, 10-quy-hoach-dong), bỏ freopen
#include <bits/stdc++.h>
using namespace std;
int n,f[2005][2005];
string s;

void truyvet(){
    string res="";
    int i=1,j=n;
    while(i<=n&&j>=i)
        if(s[i]==s[j]){
            res=res+s[i];
            i++;j--;
        }
        else
            if(f[i][j]==f[i+1][j]) i++;
            else j--;
    cout<<res;
    int k;
    if(f[1][n]%2==0) k=res.size()-1;
    else k=res.size()-2;
    for(int i=k;i>=0;i--) cout<<res[i];
}

void giai(){
    for(int i=1;i<=n;i++) f[i][i]=1;
    for(int i=n-1;i>=1;i--)
        for(int j=i+1;j<=n;j++)
            if(s[i]==s[j]) f[i][j]=f[i+1][j-1]+2;
            else f[i][j]=max(f[i+1][j],f[i][j-1]);
    truyvet();
}

int main (){
    cin>>s;n=s.size();s=' '+s;
    giai();
}
