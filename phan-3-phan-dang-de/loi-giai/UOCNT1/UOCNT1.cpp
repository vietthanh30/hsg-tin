// UOCNT1 - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 67: Code c++
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1e6 + 5;

int lpf[MAXN];   // largest prime factor
int cnt[MAXN];   // prefix counts

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    // Sàng tìm ước nguyên tố lớn nhất
    for (int i = 2; i <= n; i++) {
        if (lpf[i] == 0) { // i là số nguyên tố
            for (int j = i; j <= n; j += i) {
                lpf[j] = i; // ghi đè để giữ lại ước nguyên tố LỚN NHẤT
            }
        }
    }

    // Đếm theo ước nguyên tố lớn nhất
    for (int i = 2; i <= n; i++) {
        cnt[lpf[i]]++;
    }

    // Tính prefix
    for (int i = 2; i <= n; i++) {
        cnt[i] += cnt[i-1];
    }

    // Trả lời truy vấn
    while (q--) {
        int k;
        cin >> k;
        if (k > n) k = n; // phòng trường hợp k > n
        cout << cnt[k] << "\n";
    }

    return 0;
}
