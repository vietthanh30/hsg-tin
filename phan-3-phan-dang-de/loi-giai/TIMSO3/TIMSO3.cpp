// TIMSO3 - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 151: Code, 2022 thtb hanoi sk
#include <bits/stdc++.h>

using namespace std;

#define ll long long
#define fi first
#define se second

ll n,x,base = 1;
void sol()
{
    cin >> n >> x;
    int i = 2;
    while(i <= sqrt(x))
    {
        int cnt = 0;
        while(x % i == 0){
            x = x / i;
            cnt ++;
        }
        if(cnt % 2 == 1) base *= i;
        i ++;
    }
    if(x > 1) base *= x;
    base = n / base;
    long long res = sqrt(base);
    cout << res;
}
signed main()
{
    ios_base :: sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    if(fopen("a.inp","r"))
    {
        freopen("a.inp","r",stdin);
        freopen("a.out","w",stdout);
    }
    int t = 1;
    while(t --> 0)
        sol();
}
