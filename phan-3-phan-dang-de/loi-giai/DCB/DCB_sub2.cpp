// DCB - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 192: code C++ 70%
#include <bits/stdc++.h>
using namespace std;

#define ll long long

const int N=1e5+5;

int n, q, maxx;
int a[N],b[N];
ll s[N], g[N];

void nhap(){
    cin>>n;
    for(int i=1;i<=n;++i) cin>>a[i];
}
void xuly()
{
    for(int i=1;i<=n;i++) s[i]=s[i-1]+a[i];
    for(int i=1;i<=n;i++){
        for(int j=0;j<i;j++){
            if(s[j]==s[i]){          //doan con can bang a[j+1],...,a[i]
                b[j+1]++;
                b[i+1]--;
            }
        }
    }
    for(int i=1;i<=n;i++) b[i]=b[i-1]+b[i];
    for(int i=1;i<=n;i++) cout<<b[i]<<" ";

}



int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);

    // freopen("b.inp", "r", stdin);
    // freopen("b.out", "w", stdout);
    nhap();
    xuly();
}
