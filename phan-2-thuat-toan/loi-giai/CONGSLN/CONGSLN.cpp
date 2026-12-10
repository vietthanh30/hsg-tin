// CONGSLN - code trong "Cẩm nang thuật toán" (Phần 2, 02-xu-ly-so-lon), bỏ freopen
#include <bits/stdc++.h>
using namespace std;


string a, b, c;

string cong(string a, string b){
    while(a.size()<b.size()) a = '0'+a;
    while(b.size()<a.size()) b = '0'+b;
    int nho = 0;
    int t = 0;
    string c = "";
    for(int i=a.size()-1;i>=0;i--){
        t = (int(a[i])-48) + (int(b[i])-48) + nho;
        nho = t/10;
        if(t>9) t = t % 10;
        c = char(t+48) + c;
    }
    if(nho>0) c = "1"+c;
    return c;
}

int main(){
    cin>>a>>b;
    c = cong(a, b);
    cout<<c;
}
