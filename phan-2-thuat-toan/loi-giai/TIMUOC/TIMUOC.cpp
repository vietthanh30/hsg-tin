// TIMUOC - code trong "Cẩm nang thuật toán" (Phần 2, 07-so-hoc), bỏ freopen
#include <bits/stdc++.h>
using namespace std;

long long n,d;
int main(){
    cin>>n;
    // sửa: đếm cả ước 1 (i từ 1), so i*i <= n thay sqrt (sai số với n ~ 10^12)
    for(long long i=1;i*i<=n;i++)
        if(n%i==0) d+=(i*i==n ? 1 : 2);
    cout<<d;
}
