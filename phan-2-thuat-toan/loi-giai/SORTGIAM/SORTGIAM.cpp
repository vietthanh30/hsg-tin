// SORTGIAM - code trong "Cẩm nang thuật toán" (Phần 2, 09-sap-xep-tim-kiem-nhi-phan), bỏ freopen
#include <bits/stdc++.h> // sửa: thêm khai báo
using namespace std;

int n, k;
long long a[1000005];

bool cmp(long long x, long long y){
     if(x > y) return true;
     return false;
}

int main(){
     cin>>n>>k;
     for(int i = 1; i <= n; i++) // sửa: i <= n
          cin>>a[i];
     sort(a + 1, a + 1 + n, cmp);
     cout<<a[k];
}
