// HVCON - Hình vuông con (HSG9 Hà Nội 2018-2019, bài 4)
// Dạng 6: Tìm kiếm nhị phân đáp án + tổng tiền tố 2 chiều.
// check(v): có hình vuông k x k mà mọi ô >= v không? <=> có hình vuông không chứa ô nào < v.
//   Đánh dấu b[i][j] = (a[i][j] < v), tổng tiền tố 2D, kiểm tra mọi hình vuông trong O(1).
// Đơn điệu: v càng nhỏ càng dễ thỏa => tìm v lớn nhất. O(m n log(maxA)).
#include <bits/stdc++.h>
using namespace std;
int m, n, k; vector<vector<int>> a, S;
bool check(int v) {
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++)
            S[i][j] = S[i - 1][j] + S[i][j - 1] - S[i - 1][j - 1] + (a[i][j] < v);
    for (int i = k; i <= m; i++)
        for (int j = k; j <= n; j++)
            if (S[i][j] - S[i - k][j] - S[i][j - k] + S[i - k][j - k] == 0) return true;
    return false;
}
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    if (fopen("HVCON.INP", "r")) { freopen("HVCON.INP", "r", stdin); freopen("HVCON.OUT", "w", stdout); }
    cin >> m >> n >> k;
    a.assign(m + 1, vector<int>(n + 1)); S.assign(m + 1, vector<int>(n + 1, 0));
    for (int i = 1; i <= m; i++) for (int j = 1; j <= n; j++) cin >> a[i][j];
    int lo = 0, hi = 1000000;
    while (lo < hi) {
        int mid = (lo + hi + 1) / 2;          // tìm v lớn nhất -> làm tròn lên
        if (check(mid)) lo = mid; else hi = mid - 1;
    }
    cout << lo << "\n";
}
