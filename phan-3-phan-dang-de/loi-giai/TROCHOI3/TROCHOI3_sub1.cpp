// TROCHOI3 - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 95: code c++, sub1
#include <bits/stdc++.h>
using namespace std;

int n, q, p, x, y;
int a[105][105];

// Tính số bước dịch trái theo vòng tròn
int tinh_dich_trai(int vi_tri, int dich_den) {
    if (vi_tri <= dich_den) return vi_tri + (n - dich_den);
    return abs(dich_den - vi_tri);
}

// Tính số bước dịch phải theo vòng tròn
int tinh_dich_phai(int vi_tri, int dich_den) {
    if (vi_tri <= dich_den) return abs(dich_den - vi_tri);
    return n - vi_tri + dich_den;
}

// Hàm dịch một hàng sang trái
void dich_hang_trai(int hang, int so_lan) {
    while (so_lan--) {
        int tmp = a[hang][1];
        for (int j = 1; j < n; j++) a[hang][j] = a[hang][j + 1];
        a[hang][n] = tmp;
    }
}

// Hàm dịch một hàng sang phải
void dich_hang_phai(int hang, int so_lan) {
    while (so_lan--) {
        int tmp = a[hang][n];
        for (int j = n; j > 1; j--) a[hang][j] = a[hang][j - 1];
        a[hang][1] = tmp;
    }
}

// Hàm dịch một cột lên trên
void dich_cot_len(int cot, int so_lan) {
    while (so_lan--) {
        int tmp = a[1][cot];
        for (int i = 1; i < n; i++) a[i][cot] = a[i + 1][cot];
        a[n][cot] = tmp;
    }
}

// Hàm dịch một cột xuống dưới
void dich_cot_xuong(int cot, int so_lan) {
    while (so_lan--) {
        int tmp = a[n][cot];
        for (int i = n; i > 1; i--) a[i][cot] = a[i - 1][cot];
        a[1][cot] = tmp;
    }
}

int main() {
    // freopen("trochoi.inp", "r", stdin);
    // freopen("trochoi.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> n >> q;

    // Khởi tạo bảng số ban đầu
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            a[i][j] = (i - 1) * n + j;
        }
    }

    while (q--) {
        cin >> p >> x >> y;
        int so_buoc = 0;
        bool tim_thay = false;

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (a[i][j] == p) {  // Tìm số P trong bảng
                    // Tính số bước dịch hàng ngang
                    int buoc_trai = tinh_dich_trai(j, y);
                    int buoc_phai = tinh_dich_phai(j, y);

                    if (buoc_trai < buoc_phai) {
                        so_buoc += buoc_trai;
                        dich_hang_trai(i, buoc_trai);
                    } else {
                        so_buoc += buoc_phai;
                        dich_hang_phai(i, buoc_phai);
                    }

                    // Cập nhật vị trí mới của P sau khi dịch hàng
                    j = y;

                    // Tính số bước dịch cột dọc
                    int buoc_len = tinh_dich_trai(i, x);
                    int buoc_xuong = tinh_dich_phai(i, x);

                    if (buoc_len < buoc_xuong) {
                        so_buoc += buoc_len;
                        dich_cot_len(j, buoc_len);
                    } else {
                        so_buoc += buoc_xuong;
                        dich_cot_xuong(j, buoc_xuong);
                    }

                    cout << so_buoc << endl;
                    tim_thay = true;
                    break;
                }
            }
            if (tim_thay) break;
        }
    }
}
