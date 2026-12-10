// XEPHINH - code trong "Cẩm nang thuật toán" (Phần 2, 03-cong-thuc-toan-hoc), bỏ freopen
#include<bits/stdc++.h>
using namespace std; // sửa: thiếu
long long L,R,n,res,m   ;

bool check(long long x){
    long long s=3*(3+x)*x/2;
    if(s<=n) return true;
    else return false;
}

int main() {
    cin.tie(0)->sync_with_stdio(0); cout.tie(0);
    cin>>n;
    L=0;R=1e9;
    while(L<=R){
        m=(L+R)/2;
        if(check(m)==true){
            res=m;
            L=m+1;
        }
        else R=m-1;
    }
    cout<<res;

}
