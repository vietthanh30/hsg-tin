// RUTTIEN2 - code trong "Cẩm nang thuật toán" (Phần 2, 11-vet-can-quay-lui), bỏ freopen
#include<bits/stdc++.h>
using namespace std;
int m,n,k,d=0,s=0; // sửa: thiếu m
int a[101],x[101];
void nhap()
{
cin>>m>>n;
     for(int i=1;i<=n;i++) cin>>a[i]; // sửa: đọc từ 1 như vet(1)
}
void vet(int i)
{
    for(int j=0;j<=((m-s)/a[i]);j++)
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
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    nhap(); // sửa: thiếu gọi nhap()
    vet(1);
    cout<<d;
}
