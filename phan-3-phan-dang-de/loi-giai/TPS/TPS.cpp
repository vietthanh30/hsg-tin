// TPS - Trạm phát sóng (HSG9 Hà Nội 2022-2023, bài 3)
// Dạng 6: Tìm kiếm nhị phân đáp án + tham lam, trên vòng tròn.
// check(R): một trạm phát phủ được một cung độ dài 2R (đặt ở điểm nguyên giữa cung,
//   cung dài L cần R >= ceil(L/2) <=> 2R >= L). Trên đường thẳng: tham lam - bắt đầu
//   nhóm ở điểm chưa phủ đầu tiên, kéo dài tới khi vượt 2R.
//   Trên vòng tròn: thử mỗi trạm thu làm điểm bắt đầu (cắt vòng tại đó), N <= 1000.
// Đơn điệu: R lớn hơn thì càng dễ => chặt nhị phân R nhỏ nhất. O(N^2 log 1e6).
#include <bits/stdc++.h>
using namespace std;
const long long L = 1000000;
int n, k; vector<long long> a;
bool check(long long R) {
    for (int s = 0; s < n; s++) {
        int groups = 0; int i = 0;
        while (i < n && groups <= k) {
            long long start = a[(s + i) % n] + ((s + i) >= n ? L : 0);
            groups++;
            while (i < n && a[(s + i) % n] + ((s + i) >= n ? L : 0) - start <= 2 * R) i++;
        }
        if (groups <= k) return true;
    }
    return false;
}
int main() {
    if (fopen("TPS.INP", "r")) { freopen("TPS.INP", "r", stdin); freopen("TPS.OUT", "w", stdout); }
    cin >> n; a.resize(n);
    for (auto &x : a) cin >> x;
    cin >> k;
    sort(a.begin(), a.end());
    long long lo = 0, hi = L;
    while (lo < hi) {
        long long mid = (lo + hi) / 2;
        if (check(mid)) hi = mid; else lo = mid + 1;
    }
    cout << lo << "\n";
}
