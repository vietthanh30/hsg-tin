// CACHDEU - code trong "Cẩm nang thuật toán" (Phần 2, 03-cong-thuc-toan-hoc), bỏ freopen
#include <bits/stdc++.h>
using namespace std;

long long a,b,c,sd,sc,ssh,tong;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);

    cin>>a>>b>>c;
    sd = (a - 1)/c*c + c;
    sc = b/c * c;
    ssh = (sc - sd) / c + 1;
    tong = (sd + sc) * ssh / 2;
    cout<<tong;
}
