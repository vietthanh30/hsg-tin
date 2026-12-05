// MAXA - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 111: Code:
#include <bits/stdc++.h>
using namespace std;
#define ll long long

ll a,b,c,d,e;

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    cin >> a;
    ll c = a + a;    // sửa: bản gốc khai báo int c, d, e nên a * a tràn số khi |A| > 46340
    ll d = a - a;
    ll e = a * a;
    cout <<max({c,d,e});
}
