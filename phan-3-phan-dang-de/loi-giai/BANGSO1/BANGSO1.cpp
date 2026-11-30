// BANGSO1 - Bảng số (HSG9 Hà Nội 2014-2015, bài 4)
// Dạng 9: Loang (BFS) trên bảng, 8 hướng. Chỉ tính vùng có >= 2 ô.
#include <bits/stdc++.h>
using namespace std;
int main() {
    if (fopen("BANGSO1.INP", "r")) { freopen("BANGSO1.INP", "r", stdin); freopen("BANGSO1.OUT", "w", stdout); }
    int m, n; cin >> m >> n;
    vector<vector<int>> a(m, vector<int>(n));
    for (auto &row : a) for (auto &x : row) cin >> x;
    vector<vector<bool>> vis(m, vector<bool>(n, false));
    int regions = 0, best = 0;
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++) {
            if (vis[i][j]) continue;
            queue<pair<int, int>> q; q.push({i, j}); vis[i][j] = true;
            int area = 0;
            while (!q.empty()) {
                auto [x, y] = q.front(); q.pop(); area++;
                for (int dx = -1; dx <= 1; dx++)
                    for (int dy = -1; dy <= 1; dy++) {
                        int u = x + dx, v = y + dy;
                        if (u >= 0 && u < m && v >= 0 && v < n && !vis[u][v] && a[u][v] == a[i][j]) {
                            vis[u][v] = true; q.push({u, v});
                        }
                    }
            }
            if (area >= 2) { regions++; best = max(best, area); }
        }
    cout << regions << "\n" << best << "\n";
}
