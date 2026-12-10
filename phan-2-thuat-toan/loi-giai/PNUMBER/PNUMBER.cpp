// PNUMBER - code trong "Cẩm nang thuật toán" (Phần 2, 07-so-hoc), bỏ freopen
#include <bits/stdc++.h>
using namespace std;
#define maxx 2000005

int a, b;
int p[maxx+1];

void sang(int gh){ // sửa: tham số trùng tên macro maxx
    p[0] = 1;
    p[1] = 1;
    for (int i=2;i<=int(sqrt(gh));i++){
        if (p[i] == 0){
          int j=i*i; // sửa: khai báo j
          while(j<gh){
              p[j]=1;
              j=j+i;
          }
        }
    }
}

void xuat(){
    for (int i=a;i<=b;i++){
        if (p[i] == 0)
            cout<<i<<endl;
    }
}

int main(){
    //freopen("PNUMBER.inp", "r", stdin);
    //freopen("PNUMBER.out", "w", stdout);
    cin>>a>>b; // sửa: B -> b
    sang(2000000);
    xuat();
}
