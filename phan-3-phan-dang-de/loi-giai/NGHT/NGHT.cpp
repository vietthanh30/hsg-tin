// NGHT - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 28: code c++
#include <bits/stdc++.h>
using namespace std;

#define ll long long

struct P {
    int v;
    ll c;
};

P dp[16][16], nd[16][16];
bool ok1[16][16], ok2[16][16];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    int z[105];

    for (int i = 0; i < n; i++)
        cin >> z[i];

    for (int a = 0; a < 16; a++) {
        for (int b = 0; b < 16; b++) {
            ok1[a][b] = true;
            ok2[a][b] = true;

            for (int r = 0; r < 4; r++) {
                if (!(a >> r & 1))
                    continue;

                if (r >= 2 && (b >> (r - 2) & 1))
                    ok1[a][b] = false;

                if (r <= 1 && (b >> (r + 2) & 1))
                    ok1[a][b] = false;

                if (r > 0 && (b >> (r - 1) & 1))
                    ok2[a][b] = false;

                if (r < 3 && (b >> (r + 1) & 1))
                    ok2[a][b] = false;
            }
        }
    }

    const int NEG = -1000000000;

    for (int i = 0; i < 16; i++)
        for (int j = 0; j < 16; j++)
            dp[i][j] = {NEG, 0};

    dp[0][0] = {0, 1};

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < 16; j++)
            for (int k = 0; k < 16; k++)
                nd[j][k] = {NEG, 0};

        int al = 15;

        if (z[i])
            al ^= 1 << (z[i] - 1);

        for (int p2 = 0; p2 < 16; p2++) {
            for (int p1 = 0; p1 < 16; p1++) {
                if (dp[p2][p1].v == NEG)
                    continue;

                for (int m = 0; m < 16; m++) {
                    if (m & ~al)
                        continue;

                    if (!ok1[m][p1])
                        continue;

                    if (!ok2[m][p2])
                        continue;

                    int nv = dp[p2][p1].v +
                             __builtin_popcount((unsigned)m);

                    P &q = nd[p1][m];

                    if (nv > q.v)
                        q = {nv, dp[p2][p1].c};
                    else if (nv == q.v)
                        q.c += dp[p2][p1].c;
                }
            }
        }

        memcpy(dp, nd, sizeof(dp));
    }

    int mx = NEG;
    ll ways = 0;

    for (int i = 0; i < 16; i++) {
        for (int j = 0; j < 16; j++) {
            if (dp[i][j].v > mx) {
                mx = dp[i][j].v;
                ways = dp[i][j].c;
            }
            else if (dp[i][j].v == mx) {
                ways += dp[i][j].c;
            }
        }
    }

    cout << mx << ' ' << ways << '\n';

    return 0;
}
