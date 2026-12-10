// CSCC - code trong "Cẩm nang thuật toán" (Phần 2, 03-cong-thuc-toan-hoc), bỏ freopen
#include<bits/stdc++.h>
using namespace std;

int n;

int main(){
    cin>>n ;
    if (n==0) cout<<"1";
    else{
       int a = n%4;
       if(a == 0) cout<<6;
       if(a == 1) cout<<8;
       if(a == 2) cout<<4;
       if(a == 3) cout<<2;
    }
}
