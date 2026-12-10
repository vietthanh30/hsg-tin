// DOANLT - code trong "Cẩm nang thuật toán" (Phần 2, 05-doan-con), bỏ freopen
#include <bits/stdc++.h>
using namespace std;
int n,m,x,y;
long long s;
int a[1000009], f[1000009];

void doc (){
    cin>>n; // sửa: thiếu n
    for (int i=1;i<=n;i++) cin>>a[i];
}

void tinh_f(){
     f[0]=0;
     for (int i=1;i<=n;i++) f[i] = f[i-1] + a[i];
}

void xuly(){
     cin>>m;
     for (int i=1;i<=m;i++){
        cin>>x>>y ;
        s = f[y] - f[x-1];
        cout<<s<<endl;
     }
}

int main(){
     doc();
     tinh_f();
     xuly();

}
