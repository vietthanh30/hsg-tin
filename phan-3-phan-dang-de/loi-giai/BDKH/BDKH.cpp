// BDKH - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 213: code c, 2019 hsg9 hanoi
#include<bits/stdc++.h>
#define mino "cau2"

#define turbo ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);

const int N = 1e3 + 5;

using namespace std;

int m, n;
int p[N], res[N];

int main()
{
    // freopen(mino".inp","r",stdin);
    // freopen(mino".out","w",stdout);

    turbo

    cin >> m >> n;

    for(int i = 1; i <= m; i++)
        cin >> p[i];

    for(int i = 1; i <= n; i++)
    {
        int l, r, x;
        cin >> l >> r >> x;

        for(int j = 1; j <= m; j++)
            if( l <= p[j] && p[j] <= r )
            {
                if( (p[j] - l) % 2 == 0 )
                    res[j] += x;
                else
                    res[j] -= x;
            }
    }

    for(int i = 1; i <= m; i++)
        cout << res[i] << '\n';
}
