// NHAN - code trong "Cẩm nang thuật toán" (Phần 2, 02-xu-ly-so-lon), bỏ freopen
#include <bits/stdc++.h>
using namespace std;

string a;
long long b;

string mul(string a,long long b){
    string s="";
    long long  carry=0,x;

    for(int j=a.size()-1;j>=0;j--){
        x = (int(a[j])-48) * b + carry;
            carry = x / 10;
            s = char(x%10+48)+s;
    }
    while(carry){
         s=char(carry % 10 + 48)+s;
            carry /= 10;
    }
    return s;
}


int main() {
    cin>>a>>b;
    cout<<mul(a,b);
}
