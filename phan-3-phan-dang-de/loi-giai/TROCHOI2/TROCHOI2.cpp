// TROCHOI2 - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 108: code c++ mẫu
#include <bits/stdc++.h>
using namespace std;

long long n,m,a[1000005],i,s,ma;


int main (){
    ios_base::sync_with_stdio (false);
    cin.tie (NULL);cout.tie (NULL);
    cin>>n>>m;
    for(int i=1;i<=n;i++) cin>>a[i];
    s=0;i=1;ma=0;
    for(int j=1;j<=n;j++){
        s=s+a[j];
        while(s>=m){
            s=s-a[i];
            i++;
        }
        if((j-i+1)>ma)ma=j-i+1;
    }
    cout<<ma+1;
}
