// UOCCHUNG - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 123: code c++
#include <bits/stdc++.h>
using namespace std;

long long a,b,c,res=1;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin >> a >> b;
    c=__gcd(a,b);
    if (c==1) {
        cout << -1;
        return 0;
    }
    for (long i=2;i<=sqrt(c);i++)
        if (c%i==0) {
            res=c/i;
            break;
        }

    cout << res;
    return 0;
}
