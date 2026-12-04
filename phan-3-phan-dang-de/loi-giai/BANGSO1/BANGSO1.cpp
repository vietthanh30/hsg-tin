#include <bits/stdc++.h>
using namespace std;

const int N = 105;

int m, n;
int a[N][N];
bool vs[N][N];

// Loang 8 hướng từ ô (i, j), trả về số ô của vùng
int loang(int i, int j) {
    queue<pair<int, int>> q;
    q.push({i, j});
    vs[i][j] = true;

    int dem = 0;

    while (!q.empty()) {
        int x = q.front().first;
        int y = q.front().second;
        q.pop();
        dem++;

        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                int u = x + dx, v = y + dy;

                if (u < 1 || u > m || v < 1 || v > n)
                    continue;

                if (!vs[u][v] && a[u][v] == a[i][j]) {
                    vs[u][v] = true;
                    q.push({u, v});
                }
            }
        }
    }

    return dem;
}

int main() {
    cin >> m >> n;

    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++)
            cin >> a[i][j];

    int so_vung = 0, maxx = 0;

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (vs[i][j])
                continue;

            int s = loang(i, j);

            if (s >= 2) {
                so_vung++;
                maxx = max(maxx, s);
            }
        }
    }

    cout << so_vung << '\n' << maxx << '\n';
    return 0;
}
