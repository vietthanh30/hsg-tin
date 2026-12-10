// DKT - code trong đề HSG 9 TP Đà Nẵng 2022–2023 (de-goc/de-kiem-tra-01.pdf), bỏ freopen
#include <bits/stdc++.h>
using namespace std;

int d[256], res;
string s;

int main() {
    getline(cin, s);
    for (int i = 0; i < (int)s.size(); i++)
        d[(unsigned char)s[i]]++;   // ép kiểu để chỉ số luôn không âm
    for (int c = 0; c < 256; c++)
        if (d[c] > 1) res++;
    cout << res;
    return 0;
}
