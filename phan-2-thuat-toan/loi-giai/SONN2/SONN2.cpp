// SONN2 - code trong "Cẩm nang thuật toán" (Phần 2, 04-mang-dem-map), bỏ freopen
#include<bits/stdc++.h>
using namespace std;

int n, x;
long long a[1000005];

map<long long,int> d;

void nhap(){
    cin>>n;
    for(int i=1;i<=n;i++)  {
          cin>>a[i];
          d[a[i]]++;
    }
}

// sửa: bỏ hàm giai1 (chép sai chữ hoa, không được gọi)

void xuli(){
    long long mi = 1e9+1;
    for(int i=1;i<=n;i++){
        if(d[a[i]]==1 && a[i]<mi){
            mi = a[i];
        }
    }
    if(mi == 1e9 + 1)
        cout<<"khong";
    else cout<<mi;
}
int main(){
    nhap();
    xuli();
}
