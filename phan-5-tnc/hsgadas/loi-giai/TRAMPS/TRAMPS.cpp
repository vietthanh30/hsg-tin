#include <bits/stdc++.h>
using namespace std;

const int C = 1e6;
int n, k;
int a[2005], ke[2005];

// Phạm vi R có đủ không: mỗi trạm phát phủ một cung dài 2R
bool ok(int R) {
    // ke[i]: trạm thu đầu tiên không được phủ nếu cung bắt đầu từ trạm thu i
    int j = 0;
    for (int i = 0; i < 2 * n; i++) {
        while (j < 2 * n && a[j] - a[i] <= 2 * R)
            j++;
        ke[i] = j;
    }

    // Một cung nào đó phải bắt đầu ở một trạm thu trong khoảng 0..ke[0]: thử hết
    for (int dau = 0; dau < n && dau <= ke[0]; dau++) {
        int i = dau;
        for (int t = 1; t <= k && i < dau + n; t++)
            i = ke[i];
        if (i >= dau + n)
            return true;
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        a[i] %= C;
    }
    cin >> k;

    // Duỗi đường tròn: chép thêm một vòng nữa
    sort(a, a + n);
    for (int i = 0; i < n; i++)
        a[i + n] = a[i] + C;

    // Chặt nhị phân phạm vi nhỏ nhất
    int l = 0, r = C / 2, ans = r;
    while (l <= r) {
        int R = (l + r) / 2;
        if (ok(R)) {
            ans = R;
            r = R - 1;
        } else
            l = R + 1;
    }

    cout << ans << '\n';
    return 0;
}
