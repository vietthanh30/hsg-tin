// DEMCS2 - code trong "Cẩm nang thuật toán" (Phần 2, 03-cong-thuc-toan-hoc), bỏ freopen
#include <bits/stdc++.h> // sửa: stdtr1c++.h
using namespace std;

long long n,n1,k,s;

int main(){
     cin>>n;
     n1=n;
     k=0;
     while(n1>0){
          n1=n1/10;
          k++;
     }
     s=0;
     for(int i=1;i<=k;i++) s=s*10+1;
     cout<<k*(n+1)-s;
}
