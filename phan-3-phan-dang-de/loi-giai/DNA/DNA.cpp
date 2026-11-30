// DNA - Mạch DNA (HSG9 Hà Nội 2024-2025, bài 2)
// Dạng 3: Xử lý xâu - tách số trong xâu (số có thể nhiều chữ số!).
// Ý tưởng: duyệt xâu, gom các chữ số thành số lần lặp cnt, gặp chữ cái thì
//          in ra cnt lần ký tự bổ sung (A<->T, G<->C).
#include <bits/stdc++.h>
using namespace std;
int main() {
    if (fopen("DNA.INP", "r")) { freopen("DNA.INP", "r", stdin); freopen("DNA.OUT", "w", stdout); }
    string s; cin >> s;
    string res;
    long long cnt = 0;
    for (char ch : s) {
        if (isdigit(ch)) cnt = cnt * 10 + (ch - '0');
        else {
            char b = (ch == 'A') ? 'T' : (ch == 'T') ? 'A' : (ch == 'G') ? 'C' : 'G';
            res.append(cnt, b);
            cnt = 0;
        }
    }
    cout << res << "\n";
}
