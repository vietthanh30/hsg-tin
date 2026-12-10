// CPHUONG - code trong "Cẩm nang thuật toán" (Phần 2, 07-so-hoc), bỏ freopen
#include <bits/stdc++.h>
using namespace std;

long long n,x;

int main(){
    cin>>n;
    x = int(sqrt(n));
    if(x*x==n)
       cout<<n<<" la so chinh phuong";
    else
       cout<<n<<" khong la so chinh phuong";
}
