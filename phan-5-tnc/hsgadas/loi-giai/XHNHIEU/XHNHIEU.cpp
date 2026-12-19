#include <bits/stdc++.h>
using namespace std;

const int N = 1e6 + 5;
int a[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    for (int i = 1; i <= n; i++)
        cin >> a[i];

    // Sắp xếp để các giá trị bằng nhau đứng liền nhau, dem: số lần lặp của a[i] tính đến vị trí i
    sort(a + 1, a + n + 1);
    int ans = 0, gia_tri = 0, dem = 0;
    for (int i = 1; i <= n; i++) {
        if (i > 1 && a[i] == a[i - 1])
            dem++;
        else
            dem = 1;
        // Lớn hơn hẳn mới cập nhật nên giữ được giá trị nhỏ nhất
        if (dem > ans) {
            ans = dem;
            gia_tri = a[i];
        }
    }

    cout << gia_tri << '\n' << ans << '\n';
    return 0;
}
