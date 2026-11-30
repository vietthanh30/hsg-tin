// TROCHOI2 - Trò chơi 2 (Tuyển sinh 10 chuyên Tin ĐHSP 2024-2025, bài 3)
// Dạng 6: Tìm kiếm nhị phân trên đáp án + tổng tiền tố.
// Tính đơn điệu: các số dương nên nếu khung k thỏa mãn (mọi đoạn dài k có tổng >= m)
//   thì khung k+1 cũng thỏa mãn  => chặt nhị phân k nhỏ nhất.
// check(k): min_{i} (S[i+k] - S[i]) >= m.   Subtask n <= 5000: thử từng k, O(n^2).
// Độ phức tạp: O(n log n).
#include <bits/stdc++.h>
using namespace std;
int n; long long m; vector<long long> S;
bool check(int k) {
    for (int i = 0; i + k <= n; i++) if (S[i + k] - S[i] < m) return false;
    return true;
}
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    if (fopen("TROCHOI2.INP", "r")) { freopen("TROCHOI2.INP", "r", stdin); freopen("TROCHOI2.OUT", "w", stdout); }
    cin >> n >> m;
    S.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) { long long a; cin >> a; S[i] = S[i - 1] + a; }
    int lo = 1, hi = n;                 // check(n) luôn đúng theo đề
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (check(mid)) hi = mid; else lo = mid + 1;
    }
    cout << lo << "\n";
}
