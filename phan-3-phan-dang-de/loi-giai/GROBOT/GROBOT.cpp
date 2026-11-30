// GROBOT - Robot tặng quà (Tin học trẻ bảng B, vòng chung khảo 2020-2021, bài 2)
// Dạng 2: Số học - sàng ước nguyên tố nhỏ nhất (SPF) + đếm.
// Robot tới được a <=> d | a. Bạn ở vị trí 0 luôn được quà.
// Nếu d | a thì mọi ước nguyên tố p của d cũng chia hết a => chỉ cần xét d là số nguyên tố.
// Với mỗi |a| != 0, phân tích bằng SPF, tăng cnt[p] cho từng p phân biệt. Đáp án = (#a = 0) + max cnt.
// Độ phức tạp: O(MAX log log MAX + tổng n * log a).
#include <bits/stdc++.h>
using namespace std;
const int MX = 1000000;
int spf[MX + 1], cnt[MX + 1];
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    if (fopen("GROBOT.INP", "r")) { freopen("GROBOT.INP", "r", stdin); freopen("GROBOT.OUT", "w", stdout); }
    for (int i = 2; i <= MX; i++) if (!spf[i])
        for (int j = i; j <= MX; j += i) if (!spf[j]) spf[j] = i;
    int t; cin >> t;
    while (t--) {
        int n; cin >> n;
        int zero = 0, best = 0; vector<int> used;
        for (int i = 0; i < n; i++) {
            int a; cin >> a; a = abs(a);
            if (a == 0) { zero++; continue; }
            while (a > 1) {
                int p = spf[a];
                if (cnt[p]++ == 0) used.push_back(p);
                best = max(best, cnt[p]);
                while (a % p == 0) a /= p;
            }
        }
        cout << zero + best << "\n";
        for (int p : used) cnt[p] = 0;            // dọn mảng cho bộ test sau
    }
}
