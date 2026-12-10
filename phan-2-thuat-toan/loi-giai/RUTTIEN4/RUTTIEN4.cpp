// RUTTIEN4 - code trong "Cẩm nang thuật toán" (Phần 2, 11-vet-can-quay-lui), bỏ freopen
#include<bits/stdc++.h>
using namespace std;
int n,m,s=0, d=0;
int a[100], x[100]={0};
bool check[100]={true};
void nhap()
{
    cin>>n>>m;
    for(int i=1;i<=n;i++) cin>>a[i];
}
void xuat(int i)
{
    for(int j=1;j<=i;j++)
        cout<<x[j]<<" ";
    cout<<endl;
}
void vet(int i)
{
    for(int j=1;j<=n;j++)
    {
        if(check[j]==true)
        {
            x[i]=j;
            s=s+a[j];
            check[j]=false;
            if(s>=m)
            {
                if(s==m)
                {
                    //xuat(i);
                    d++;
                }
            }
            else vet(i+1);
            s=s-a[j];
            check[j]=true;
        }
    }
}
int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    nhap();
    for(int i=1;i<=n;i++) check[i]=true;
    vet(1);
    cout<<d;
}
