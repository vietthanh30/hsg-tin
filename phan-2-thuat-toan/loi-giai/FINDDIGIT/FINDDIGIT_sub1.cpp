// FINDDIGIT - code trong "Cẩm nang thuật toán" (Phần 2, 01-ky-thuat-can-luu-y), bỏ freopen – chỉ subtask N ≤ 10^4
#include <bits/stdc++.h>
using namespace std;
#define ll long long

ll k,L,R,res,m,x,a;
string s="";

void sub1(){
    string si;
    int i=a;
    while(s.size()<k){
        si=to_string(i);
        s=s+si;
        i=i+2;
    }

    cout<<s[k-1];
}


int main(){
    cin>>a>>k;
    sub1();
}
