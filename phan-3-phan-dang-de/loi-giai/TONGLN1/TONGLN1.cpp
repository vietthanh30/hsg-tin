// TONGLN1 - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 105: code c++ mẫu
#include <bits/stdc++.h>
using namespace std;

long long n,d,r;

int main (){
    cin >> n;
    d=1;
    for (int i = 2; i <= sqrt(n); i++){
        if(n % i == 0){
            d=i;
            break;
        }
    }
    if(d==1) r=n-2;
    else r=n - d;
    cout<<r;
}
