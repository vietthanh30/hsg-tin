// BACTHANG1 - code trong "Cẩm nang thuật toán" (Phần 2, 10-quy-hoach-dong), bỏ freopen
#include <bits/stdc++.h>
using namespace std;
int n;
long long f[55];

void giai(){
    f[2]=1;f[3]=2;
    for(int i=4;i<=n;i++)
        f[i]=f[i-1]+f[i-2];
    cout<<f[n];
}

int main(){
    cin>>n;
    giai();
}
