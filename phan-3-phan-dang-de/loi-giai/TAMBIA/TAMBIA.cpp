// TAMBIA - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 227: Code C mẫu
#include<bits/stdc++.h>
using namespace std;
#define ll long long

typedef pair<int,int> pii;
typedef vector<int> vi;
typedef vector<pii> vii;

int x,n , m , k;
int d[100005];

void nhap()
{
    cin >> m >> n >> k;
    for(int i=1;i<=m;i++)
        for(int j=1;j<=n;j++)
    {
        cin >> x;
        d[x]++;
    }
}

bool ss(int x, int y)
{
    return x > y;
}

void xuli()
{
    sort(d+1, d+100000+1, ss);
    ll ans = 0;
    for(int i=1;i<=k;i++) ans += d[i];
        cout << ans << endl;
}
int main()
{
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    // freopen("tambia.inp","r",stdin);
    // freopen("tambia.out","w",stdout);

        nhap();
        xuli();
}
