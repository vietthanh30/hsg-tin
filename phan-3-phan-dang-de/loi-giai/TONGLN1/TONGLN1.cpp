// TONGLN1 - Tổng lớn nhất (Tuyển sinh 10 chuyên Tin ĐHSP 2024-2025, bài 1)
// Dạng 2: Số học - ước, số nguyên tố. Bài "nhận xét toán" trước khi code.
// Nhận xét: d = gcd(m, n) chia hết cả n và m nên chia hết n - m  =>  d <= n - m
//   => gcd(m, n) + m <= n. Dấu bằng khi d = n - m, tức m = n - d với d là ước của n.
//   Muốn m lớn nhất thì d nhỏ nhất (d >= 2 vì m <= n-2) => d = p = ước nguyên tố nhỏ nhất.
//   Nếu n nguyên tố: mọi m đều có gcd = 1, chọn m = n - 2.
// Subtask n <= 1e4: thử mọi m, tính gcd. Full: tìm p bằng duyệt i đến sqrt(n) (~1e7).
#include <bits/stdc++.h>
using namespace std;
int main() {
    if (fopen("TONGLN1.INP", "r")) { freopen("TONGLN1.INP", "r", stdin); freopen("TONGLN1.OUT", "w", stdout); }
    long long n; cin >> n;
    long long p = -1;
    for (long long i = 2; i * i <= n; i++)
        if (n % i == 0) { p = i; break; }
    cout << (p == -1 ? n - 2 : n - p) << "\n";
}
