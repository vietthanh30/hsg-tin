// DSCP - code trong "Cẩm nang thuật toán" (Phần 2, 07-so-hoc), bỏ freopen
#include <bits/stdc++.h>
using namespace std;

long long n,x;

int main(){
    cin>>n;
    x = sqrtl(n);
    // sửa: sqrt số thực có thể lệch 1 khi n ~ 10^18, chỉnh lại cho đúng
    while (x * x > n) x--;
    while ((x + 1) * (x + 1) <= n) x++;
    cout<<x;
}
