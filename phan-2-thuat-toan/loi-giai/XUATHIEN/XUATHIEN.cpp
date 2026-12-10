// XUATHIEN - code trong "Cẩm nang thuật toán" (Phần 2, 09-sap-xep-tim-kiem-nhi-phan), bỏ freopen
#include <bits/stdc++.h>
using namespace std;
int m,n,d=0;
int a[100001],b[100001];

void nhap(){
    cin>>m>>n;
    for(int i=1;i<=m;i++)
        cin>>a[i];
    for(int i=1;i<=n;i++)
        cin>>b[i];
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    nhap();
    sort(b+1,b+1+n);
    for(int i=1;i<=m;i++){
          int j=lower_bound(b+1,b+1+n,a[i]) - b; // sửa: khai báo j, b+1+n
          if(b[j]==a[i]) d++;
    }
    cout<<d;
}
