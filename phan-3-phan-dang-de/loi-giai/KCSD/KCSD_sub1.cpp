// KCSD - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 203: code c++, 50
#include<bits/stdc++.h>
using namespace std;


string so_to_xau(long long x){
    string st="";
    int a;
    while(x>0){
        a=x%10;
        st=char(a+48)+st;
        x=x/10;
    }
    return st;
}

int main(){
    int n,k;
    cin>>n>>k;
    long long s= 1;
    for(int i=1;i<=n;i++){
        s=s*i;
    }
    string st = so_to_xau(s);
    for(int i=0;i<k;i++){
        cout<<st[i];
    }
}
