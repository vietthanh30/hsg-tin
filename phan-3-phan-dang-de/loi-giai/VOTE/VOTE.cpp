#include <bits/stdc++.h>
using namespace std;

const int N = 5005;

int d[N];    // d[j] = số phiếu của người j

// Bảng có tới 25 triệu ô nên đọc từng ký tự qua bộ đệm fread cho nhanh
char buf[1 << 16];
int len = 0, pos = 0;

int doc_ky_tu() {
    if (pos == len) {
        len = fread(buf, 1, sizeof(buf), stdin);
        pos = 0;

        if (len <= 0)
            return EOF;
    }

    return buf[pos++];
}

bool la_trang(int c) {
    return c == ' ' || c == '\n' || c == '\r' || c == '\t';
}

int main() {
    int n = 0;
    int c = doc_ky_tu();

    while (!isdigit(c))
        c = doc_ky_tu();

    while (isdigit(c)) {
        n = n * 10 + (c - '0');
        c = doc_ky_tu();
    }

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            while (la_trang(c))
                c = doc_ky_tu();

            // Một ô là một cụm ký tự; chỉ đúng "X" mới là phiếu hợp lệ
            int dai = 0;
            bool toan_x = true;

            while (c != EOF && !la_trang(c)) {
                if (c != 'X')
                    toan_x = false;

                dai++;
                c = doc_ky_tu();
            }

            if (toan_x && dai == 1)
                d[j]++;
        }
    }

    int ma = 0;

    for (int j = 1; j <= n; j++)
        ma = max(ma, d[j]);

    int r = 0;

    for (int j = 1; j <= n; j++)
        if (d[j] == ma)
            r++;

    printf("%d %d\n", r, ma);

    bool dau = true;

    for (int j = 1; j <= n; j++) {
        if (d[j] == ma) {
            if (!dau)
                printf(" ");

            printf("%d", j);
            dau = false;
        }
    }

    printf("\n");
    return 0;
}
