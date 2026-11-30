// SNTLN - Số nguyên tố lớn nhất (HSG9 Hà Nội 2019-2020, bài 3)
// Dạng 2: Sàng Eratosthenes + duyệt xâu con.
// P < 1e5 nên chỉ cần xét xâu con gồm toàn chữ số, độ dài <= 5. Sàng sẵn tới 1e5.
#include <bits/stdc++.h>
using namespace std;
int main() {
    if (fopen("SNTLN.INP", "r")) { freopen("SNTLN.INP", "r", stdin); freopen("SNTLN.OUT", "w", stdout); }
    const int MX = 100000;
    vector<bool> isPrime(MX, true);
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; i * i < MX; i++) if (isPrime[i])
        for (int j = i * i; j < MX; j += i) isPrime[j] = false;
    string t; getline(cin, t);
    int best = -1;
    for (int i = 0; i < (int)t.size(); i++) {
        int v = 0;
        for (int len = 1; len <= 5 && i + len <= (int)t.size() && isdigit(t[i + len - 1]); len++) {
            v = v * 10 + (t[i + len - 1] - '0');
            if (isPrime[v]) best = max(best, v);
        }
    }
    cout << best << "\n";
}
