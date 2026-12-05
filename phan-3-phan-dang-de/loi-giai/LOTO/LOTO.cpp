// LOTO - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 20: code ct+
#include <bits/stdc++.h>
using namespace std;

#define ll long long

const int V = 2026;

int pos[V + 1];
int fr[V + 1];
int cnt[8];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int task, M, K, C;
    cin >> task;
    cin >> M >> K >> C;

    for (int i = 1; i <= M; i++) {
        int x;
        cin >> x;
        pos[x] = i;
    }

    int J;
    cin >> J;

    while (J--) {
        int x = 0, y = 0, z = 0;
        for (int i = 0; i < K; i++) {
            int v;
            cin >> v;
            fr[v]++;

            int p = pos[v];

            if (p > 0) {
                z++;

                if (p <= K)
                    y++;

                if (p < K)
                    x++;
            }
        }

        int g;

        if (y == K)
            g = 1;
        else if (z == K)
            g = 2;
        else if (x >= K - 1)
            g = 3;
        else if (y >= K - 1)
            g = 4;
        else if (z >= K - 1)
            g = 5;
        else if (z >= K - 2)
            g = 6;
        else
            g = 7;

        cnt[g]++;
    }

    if (task == 1) {
        cout << cnt[C] << '\n';
        return 0;
    }

    int mx = 0;
    for (int i = 1; i <= V; i++)
        mx = max(mx, fr[i]);

    bool fst = true;

    for (int i = 1; i <= V; i++) {
        if (fr[i] == mx) {
            if (!fst)
                cout << ' ';

            cout << i;
            fst = false;
        }
    }

    cout << '\n';
    return 0;
}
