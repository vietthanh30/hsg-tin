// CHUSO0 - code trong "Cẩm nang thuật toán" (Phần 2, 07-so-hoc), bỏ freopen
#include <bits/stdc++.h>
using namespace std;
int n;

int dem(int x){
    int d = 0;
    while (x % 5 == 0){
        x=x/5;
        d++;
    }
    return d;
}
int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>n;
    int res = 0;
    for (int i = 1; i <= n; i++)
    {
        res += dem(i); // sửa: hàm tên dem
    }
    cout<<res;
}
