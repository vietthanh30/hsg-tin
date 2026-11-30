// DUONGBANG - Xây dựng đường băng (HSG9 Hà Nội 2016-2017, bài 4)
// Dạng 7: Tổng tiền tố 2 chiều.
// Chi phí mỗi ô = |a - h| >= 0 nên hình chữ nhật càng nhỏ càng rẻ => chỉ cần xét đúng
//   kích thước d x r (theo cả 2 chiều đặt: d hàng x r cột hoặc r hàng x d cột).
// Tiền tố 2D của c[i][j] = |a[i][j] - h|, mỗi hình chữ nhật tính trong O(1). O(m n).
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    if (fopen("DUONGBANG.INP", "r")) { freopen("DUONGBANG.INP", "r", stdin); freopen("DUONGBANG.OUT", "w", stdout); }
    int m, n, d, r; long long h;
    cin >> m >> n >> d >> r >> h;
    vector<vector<long long>> S(m + 1, vector<long long>(n + 1, 0));
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++) {
            long long a; cin >> a;
            S[i][j] = S[i - 1][j] + S[i][j - 1] - S[i - 1][j - 1] + llabs(a - h);
        }
    long long best = LLONG_MAX;
    auto tryRect = [&](int H, int W) {
        for (int i = H; i <= m; i++)
            for (int j = W; j <= n; j++)
                best = min(best, S[i][j] - S[i - H][j] - S[i][j - W] + S[i - H][j - W]);
    };
    tryRect(d, r); tryRect(r, d);
    cout << (best == LLONG_MAX ? -1 : best) << "\n";
}
