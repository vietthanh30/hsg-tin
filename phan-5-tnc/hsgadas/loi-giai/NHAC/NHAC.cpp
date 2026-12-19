#include <bits/stdc++.h>
using namespace std;

#define ll long long
const int N = 1e5 + 5;
pair<int, int> a[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> a[i].first;
        a[i].second = i;
    }

    // Bài ngắn ghi trước; cùng thời lượng thì mã số nhỏ ghi trước
    sort(a + 1, a + n + 1);

    // d: thời gian tìm và phát bài thứ i trên băng
    ll d = 0, tong = 0;
    for (int i = 1; i <= n; i++) {
        d += a[i].first;
        tong += d;
        cout << a[i].second << ' ' << d << '\n';
    }

    cout << tong << '\n';
    return 0;
}
