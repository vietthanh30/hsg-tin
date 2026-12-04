// CDIV - Tìm ước chung lớn nhất (HSG9 - Đề kiểm tra số 2, bài 1)
// Đếm theo ước: cnt[v] = số lần v xuất hiện. Duyệt d từ lớn xuống nhỏ, đếm số phần tử
// là bội của d (d, 2d, 3d, ...); d đầu tiên có >= 2 bội chính là đáp án.
// Độ phức tạp: M/1 + M/2 + ... + M/M = O(M log M), M = max ai = 10^6.
#include <bits/stdc++.h>
using namespace std;
int main() {
    if (fopen("CDIV.INP", "r")) { freopen("CDIV.INP", "r", stdin); freopen("CDIV.OUT", "w", stdout); }
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; cin >> n;
    int M = 0;
    vector<int> a(n);
    for (int &x : a) { cin >> x; M = max(M, x); }
    vector<int> cnt(M + 1, 0);
    for (int x : a) cnt[x]++;
    for (int d = M; d >= 1; d--) {
        int c = 0;
        for (int v = d; v <= M && c < 2; v += d) c += cnt[v];
        if (c >= 2) { cout << d << "\n"; return 0; }
    }
}
