// MQSO - Máy quét số (Tuyển sinh 10 chuyên Tin ĐHSP 2024-2025, bài 2)
// Dạng 9: Duyệt + tách chữ số. n <= 1e7 nên duyệt mọi số, mỗi số tách <= 8 chữ số (~8e7 phép).
// Chú ý: dòng 2 có thể rỗng (không có chữ số hỏng) -> đọc bằng getline.
#include <bits/stdc++.h>
using namespace std;
int main() {
    if (fopen("MQSO.INP", "r")) { freopen("MQSO.INP", "r", stdin); freopen("MQSO.OUT", "w", stdout); }
    long long n; cin >> n;
    string s, line;
    getline(cin, line);           // bỏ phần còn lại của dòng 1
    if (getline(cin, line)) s = line;
    bool bad[10] = {};
    for (char c : s) if (isdigit(c)) bad[c - '0'] = true;
    long long cnt = 0;
    for (long long x = 1; x <= n; x++) {
        long long t = x; bool ok = true;
        while (t > 0) { if (bad[t % 10]) { ok = false; break; } t /= 10; }
        if (ok) cnt++;
    }
    cout << cnt << "\n";
}
