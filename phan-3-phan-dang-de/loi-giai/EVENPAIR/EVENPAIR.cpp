// EVENPAIR - Cặp số chẵn (Tin học trẻ bảng B, vòng chung khảo 2021-2022, bài 1)
// Dạng 1: Toán tổ hợp - đếm phần bù.
// Tổng số cặp A <= B: N(N+1)/2. A*B lẻ <=> A, B đều lẻ: có o = (N+1)/2 số lẻ
//   => o(o+1)/2 cặp lẻ. Đáp án = N(N+1)/2 - o(o+1)/2.
#include <bits/stdc++.h>
using namespace std;
int main() {
    if (fopen("EVENPAIR.INP", "r")) { freopen("EVENPAIR.INP", "r", stdin); freopen("EVENPAIR.OUT", "w", stdout); }
    long long n; cin >> n;
    long long o = (n + 1) / 2;
    cout << n * (n + 1) / 2 - o * (o + 1) / 2 << "\n";
}
