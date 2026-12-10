// SO - code trong "Cẩm nang thuật toán" (Phần 2, 02-xu-ly-so-lon), bỏ freopen
#include <bits/stdc++.h>
using namespace std;

string a, b;

int main() {
    cin>>a>>b;
    while(a.size()<b.size()) a='0'+a;
    while(a.size()>b.size()) b='0'+b;
    if(a > b) cout<<"1";
    if(a < b) cout<<"-1";
    if(a == b) cout<<"0";
}
