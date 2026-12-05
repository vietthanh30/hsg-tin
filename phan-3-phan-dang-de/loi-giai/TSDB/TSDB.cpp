// TSDB - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 220: Code c++
#include<bits/stdc++.h>
using namespace std;
#define ll long long

int i , j , n , m , k;
int snt[1000005] ;

void sangnt()
{
    for(int i=2;i<=1000000;i++) snt[i] = 1;
    for(int i=2;i*i<=1000000;i++)
    {
        if(!snt[i]) continue;
        for(int j = i * i; j <= 1000000; j += i) snt[j] = 0;
    }
}

int tongcs(int s)
{
    int ans = 0;
    while(s > 0)
    {
        int tam = s % 10;
        ans = ans + tam * tam;
        s /= 10;
    }
    return ans;
}

void nhap()
{
    cin >> n;
}

void xuli()
{
    sangnt();
    n++;
    while(true)
    {
        if(snt[tongcs(n)])
        {
            cout << n << endl;
            return;
        }
        n++;
    }
    cout << -1 << endl;
}

int main()
{
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    // freopen("tsdb.inp","r",stdin);
    // freopen("tsdb.out","w",stdout);
    int t = 1;
    while( t-- )
    {
        nhap();
        xuli();
    }
}
