// RUTTIEN1 - code trong "Cẩm nang thuật toán" (Phần 2, 11-vet-can-quay-lui), bỏ freopen
#include<bits/stdc++.h>
using namespace std; // sửa: thiếu std
int a,b,c,d,m,s,x1,x2,x3,x4;
int main()
{
    //freopen("RUTTIEN1.inp","r",stdin);
    //freopen("RUTTIEN1.out","w",stdout);
    cin>>m>>a>>b>>c>>d;
    int S=0;
    for(x1=0;x1<=m/a;x1++) // sửa: i -> x1
        for(x2=0;x2<=(m-x1*a)/b;x2++) // sửa: j -> x2
            for(x3=0;x3<=(m-x1*a-x2*b)/c;x3++) // sửa: chia cho c
              if((m-x1*a-x2*b-x3*c)%d==0)
              {
                   x4=(m-x1*a-x2*b-x3*c)/d; // sửa: ngoặc, / thay %
                   s++;
              }
    cout<<s;
}
