// RUTTIEN3 - code trong "Cẩm nang thuật toán" (Phần 2, 11-vet-can-quay-lui), bỏ freopen – vét cạn 2^n, chỉ đủ cho n nhỏ
#include<bits/stdc++.h>
using namespace std;
int m,n, s=0,d=0;;
int x[101], a[101];
void nhap()
{
     cin>>m>>n;
     for(int i=1;i<=n;i++) cin>>a[i]; // sửa: đọc từ 1 như vet(1)
}
void vet(int i)
{
    for(int j=0;j<=1;j++)
    {
        x[i]=j;
        s=s+x[i]*a[i];
        if(i==n)
        {
            if(s==m) d++;
        }
        else vet(i+1);
            s=s-x[i]*a[i];
    }
}
int main()
{
    nhap(); // sửa: thiếu gọi nhap()
    vet(1);
    cout<<d;
}
