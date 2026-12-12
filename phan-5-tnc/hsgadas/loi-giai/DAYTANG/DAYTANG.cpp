#include <bits/stdc++.h>
using namespace std;

int c[105];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    for (int i = 0; i < n; i++)
        cin >> c[i];

    // len: độ dài dãy con tăng liên tục kết thúc tại i
    // Dùng >= để khi bằng nhau thì lấy dãy con cuối cùng
    int len = 1, best = 1, cuoi = 0;
    for (int i = 1; i < n; i++) {
        if (c[i] > c[i - 1])
            len++;
        else
            len = 1;
        if (len >= best) {
            best = len;
            cuoi = i;
        }
    }

    cout << best << '\n';
    for (int i = cuoi - best + 1; i <= cuoi; i++)
        cout << c[i] << ' ';
    cout << '\n';
    return 0;
}
