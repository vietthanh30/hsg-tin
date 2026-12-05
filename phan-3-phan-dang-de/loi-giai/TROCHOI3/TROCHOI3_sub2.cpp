// TROCHOI3 - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 98: code c++, sub2
#include <bits/stdc++.h>
using namespace std;

int n, q, p, x, y;
int a[1505][1505]; // Ma trận lưu trạng thái
int tam[1505];     // Mảng tạm lưu giá trị khi xoay hàng/cột

// Tính số bước dịch trái cần thiết
int so_buoc_trai(int vi_tri, int dich_den) {
    if (vi_tri <= dich_den) return vi_tri + (n - dich_den);
    return abs(dich_den - vi_tri);
}

// Tính số bước dịch phải cần thiết
int so_buoc_phai(int vi_tri, int dich_den) {
    if (vi_tri <= dich_den) return abs(dich_den - vi_tri);
    return n - vi_tri + dich_den;
}

// Dịch hàng sang trái hoặc phải
void dich_hang(int hang, int buoc, bool sang_phai) {
    for (int i = 1; i <= n; i++) tam[i] = a[hang][i];

    for (int i = 1; i <= n; i++) {
        if (sang_phai) a[hang][i] = tam[(i - buoc - 1 + n) % n + 1];
        else a[hang][i] = tam[(i + buoc - 1) % n + 1];
    }
}

// Dịch cột lên hoặc xuống
void dich_cot(int cot, int buoc, bool xuong) {
    for (int i = 1; i <= n; i++) tam[i] = a[i][cot];

    for (int i = 1; i <= n; i++) {
        if (xuong) a[i][cot] = tam[(i - buoc - 1 + n) % n + 1];
        else a[i][cot] = tam[(i + buoc - 1) % n + 1];
    }
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

  //  freopen("trochoi.inp", "r", stdin);
   // freopen("trochoi.out", "w", stdout);

    cin >> n >> q;

    // Khởi tạo bảng ban đầu
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) a[i][j] = (i - 1) * n + j;
    }

    // Xử lý từng lượt chơi
    while (q--) {
        cin >> p >> x >> y;
        int so_buoc = 0;
        bool tim_thay = false;

        // Tìm vị trí của số P trong ma trận
        for (int i = 1; i <= n && !tim_thay; i++) {
            for (int j = 1; j <= n; j++) {
                if (a[i][j] == p) {
                    // Dịch hàng
                    int buoc_trai = so_buoc_trai(j, y);
                    int buoc_phai = so_buoc_phai(j, y);

                    if (buoc_trai < buoc_phai) {
                        so_buoc += buoc_trai;
                        dich_hang(i, buoc_trai, false);
                    } else {
                        so_buoc += buoc_phai;
                        dich_hang(i, buoc_phai, true);
                    }

                    // Dịch cột
                    int buoc_len = so_buoc_trai(i, x);
                    int buoc_xuong = so_buoc_phai(i, x);

                    if (buoc_len < buoc_xuong) {
                        so_buoc += buoc_len;
                        dich_cot(y, buoc_len, false);
                    } else {
                        so_buoc += buoc_xuong;
                        dich_cot(y, buoc_xuong, true);
                    }

                    tim_thay = true;
                    cout << so_buoc << "\n";
                    break;
                }
            }
        }
    }
    return 0;
}
