// VOTE - Bỏ phiếu (HSG9 Hà Nội 2020-2021, bài 2)
// Mảng đếm cnt[j]; chỉ ô đúng bằng "X" mới là phiếu hợp lệ. 25 triệu ô -> đọc qua bộ đệm fread.
#include <bits/stdc++.h>
using namespace std;
// 25 triệu ô (~50 MB) -> tự đọc qua bộ đệm fread, nhanh hơn cin/getchar nhiều lần.
static char buf[1 << 16];
int len = 0, pos = 0;
int gc() {
    if (pos == len) { len = fread(buf, 1, sizeof buf, stdin); pos = 0; if (len <= 0) return EOF; }
    return buf[pos++];
}
int cnt[5005];
int main() {
    if (fopen("VOTE.INP", "r")) { freopen("VOTE.INP", "r", stdin); freopen("VOTE.OUT", "w", stdout); }
    int n = 0, ch = gc();
    while (ch < '0' || ch > '9') ch = gc();
    while (ch >= '0' && ch <= '9') { n = n * 10 + (ch - '0'); ch = gc(); }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            while (ch == ' ' || ch == '\n' || ch == '\r' || ch == '\t') ch = gc();
            int dai = 0; bool toanX = true;          // một ô = một "từ" ngăn bởi dấu cách
            while (ch != EOF && ch != ' ' && ch != '\n' && ch != '\r' && ch != '\t') {
                if (ch != 'X') toanX = false;
                dai++; ch = gc();
            }
            if (toanX && dai == 1) cnt[j]++;        // chỉ đúng "X" là phiếu hợp lệ
        }
    int mx = *max_element(cnt, cnt + n), soNguoi = 0;
    for (int j = 0; j < n; j++) if (cnt[j] == mx) soNguoi++;
    printf("%d %d\n", soNguoi, mx);
    bool dau = true;
    for (int j = 0; j < n; j++)
        if (cnt[j] == mx) { printf(dau ? "%d" : " %d", j + 1); dau = false; }
    printf("\n");
}
