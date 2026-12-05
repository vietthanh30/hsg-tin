// EVENPAIR - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 156: Code C++ mẫu
#include<bits/stdc++.h>
using namespace std;
#define ll long long

void fre() {
    if(fopen("DOWRY.inp", "r")) {
    //    freopen("DOWRY.inp", "r", stdin);
      //  freopen("DOWRY.out", "w", stdout);
    }
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
}

ll n,a,b,x,y;

int main() {   // sửa: bản gốc thiếu kiểu int (g++ báo lỗi)
    fre();
    cin>>n;
    ll x = n/2;
    ll y = n - x;
    ll u = (x*(x-1))/2 + x;
    ll v = x*y;
    cout<<(u + v);//<<x<<" "<<y;


}
