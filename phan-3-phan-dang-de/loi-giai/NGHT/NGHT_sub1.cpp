// NGHT - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 24: code c++
#include <bits/stdc++.h>
using namespace std;

#define ll long long

const int N = 30;
const int NEG = -1000000000;

struct Node {
    int mx;
    ll cnt;
};

int n, z[N];
Node dp[N][16][16];
bool vis[N][16][16];

bool ok1[16][16];
bool ok2[16][16];

Node solve(int i, int p2, int p1) {
    if (i == n)
        return {0, 1};

    if (vis[i][p2][p1])
        return dp[i][p2][p1];

    vis[i][p2][p1] = true;

    Node res = {NEG, 0};
    int al = 15;

    if (z[i])
        al ^= 1 << (z[i] - 1);

    for (int m = 0; m < 16; m++) {
        if (m & ~al)
            continue;

        if (!ok1[m][p1])
            continue;

        if (!ok2[m][p2])
            continue;

        Node t = solve(i + 1, p1, m);

        int nv = t.mx + __builtin_popcount((unsigned)m);

        if (nv > res.mx) {
            res.mx = nv;
            res.cnt = t.cnt;
        }
        else if (nv == res.mx) {
            res.cnt += t.cnt;
        }
    }

    return dp[i][p2][p1] = res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;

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

    Node ans = solve(0, 0, 0);

    cout << ans.mx << ' ' << ans.cnt << '\n';

    return 0;
}
