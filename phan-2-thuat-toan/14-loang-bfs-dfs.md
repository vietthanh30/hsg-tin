# Chương 14. Loang – BFS/DFS

*(Cẩm nang: MLT, loang BFS trạng thái. Bộ đề: BANGSO1 2015, DCC 2016)*

## 14.1. Đếm miền liên thông trên bảng (MLT, BANGSO1)

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<string> g = {"11000", "11011", "00010", "10000"};
    int m = g.size(), n = g[0].size();
    vector<vector<bool>> vis(m, vector<bool>(n, false));
    const int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};
    int regions = 0, best = 0;
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++) {
            if (g[i][j] != '1' || vis[i][j]) continue;
            regions++;
            int area = 0;
            queue<pair<int, int>> q; q.push({i, j}); vis[i][j] = true;
            while (!q.empty()) {
                auto [x, y] = q.front(); q.pop(); area++;
                for (int d = 0; d < 4; d++) {
                    int u = x + dx[d], v = y + dy[d];
                    if (u < 0 || u >= m || v < 0 || v >= n) continue;
                    if (g[u][v] == '1' && !vis[u][v]) { vis[u][v] = true; q.push({u, v}); }
                }
            }
            best = max(best, area);
        }
    cout << regions << " " << best << "\n";   // 3 4
}
```

- **8 hướng** (BANGSO1): `dx, dy` duyệt −1..1 cả hai, bỏ (0,0) → [lời giải](../phan-3-phan-dang-de/loi-giai/BANGSO1/BANGSO1.cpp).
- **Đánh dấu khi đẩy vào hàng đợi**, không phải khi lấy ra (tránh đẩy trùng).

## 14.2. Đường đi ngắn nhất trên bảng (BFS)

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<string> g = {"S..#", ".#..", "...T"};
    int m = g.size(), n = g[0].size();
    vector<vector<int>> dist(m, vector<int>(n, -1));
    queue<pair<int, int>> q; q.push({0, 0}); dist[0][0] = 0;
    const int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};
    while (!q.empty()) {
        auto [x, y] = q.front(); q.pop();
        for (int d = 0; d < 4; d++) {
            int u = x + dx[d], v = y + dy[d];
            if (u >= 0 && u < m && v >= 0 && v < n && g[u][v] != '#' && dist[u][v] == -1) {
                dist[u][v] = dist[x][y] + 1; q.push({u, v});
            }
        }
    }
    cout << dist[2][3] << "\n";   // 5
}
```

## 14.3. DFS đệ quy

Ngắn gọn nhưng **dễ tràn stack** khi bảng lớn (≥ 10^5 ô liên tiếp). Đi thi nên dùng BFS.

```cpp
#include <bits/stdc++.h>
using namespace std;
int m = 3, n = 3; vector<string> g = {"aab", "abb", "ccb"};
bool vis[3][3];
int dfs(int x, int y) {
    vis[x][y] = true; int s = 1;
    const int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};
    for (int d = 0; d < 4; d++) {
        int u = x + dx[d], v = y + dy[d];
        if (u >= 0 && u < m && v >= 0 && v < n && !vis[u][v] && g[u][v] == g[x][y]) s += dfs(u, v);
    }
    return s;
}
int main() { cout << dfs(0, 0) << "\n"; }   // 3 ô 'a'
```

## 14.4. BFS trạng thái

Mỗi **trạng thái** (số, cấu hình, …) là một đỉnh; mỗi phép biến đổi là một cạnh. Ví dụ: từ số a, mỗi bước được ×2 hoặc −1, số bước ít nhất để thành b.

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    int a = 4, b = 17, LIM = 100000;
    vector<int> d(LIM + 1, -1);
    queue<int> q; q.push(a); d[a] = 0;
    while (!q.empty()) {
        int x = q.front(); q.pop();
        for (int y : {x * 2, x - 1})
            if (y >= 0 && y <= LIM && d[y] == -1) { d[y] = d[x] + 1; q.push(y); }
    }
    cout << d[b] << "\n";
}
```

---

## Bài tập
1. **MLT** – đếm miền liên thông bảng 0/1 (1000×1000).
2. **BANGSO1 (HSG 2015)** – vùng số 8 hướng, chỉ tính vùng ≥ 2 ô.
3. Mã đi tuần: số bước ít nhất của quân Mã từ ô A đến ô B trên bàn cờ n×n.
