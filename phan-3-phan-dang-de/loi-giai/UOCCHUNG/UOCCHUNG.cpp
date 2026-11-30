// UOCCHUNG - Ước chung (HSG9 Hà Nội 2023-2024, bài 2)
// Dạng 2: Số học - UCLN + ước nguyên tố nhỏ nhất.
// Mọi ước chung của A, B là ước của g = gcd(A, B). Ước lớn nhất là g,
//   ước lớn thứ hai là g / p với p là ước nguyên tố nhỏ nhất của g. g = 1 -> -1.
// Subtask A,B <= 1000: duyệt d từ min(A,B) xuống 1, đếm ước chung.
// Độ phức tạp: O(log + sqrt(g)) ~ 1e6.
#include <bits/stdc++.h>
using namespace std;
int main() {
    if (fopen("UOCCHUNG.INP", "r")) { freopen("UOCCHUNG.INP", "r", stdin); freopen("UOCCHUNG.OUT", "w", stdout); }
    long long a, b; cin >> a >> b;
    long long g = gcd(a, b);
    if (g == 1) { cout << -1 << "\n"; return 0; }
    long long p = g;                      // nếu g nguyên tố thì p = g, đáp án 1
    for (long long i = 2; i * i <= g; i++) if (g % i == 0) { p = i; break; }
    cout << g / p << "\n";
}
