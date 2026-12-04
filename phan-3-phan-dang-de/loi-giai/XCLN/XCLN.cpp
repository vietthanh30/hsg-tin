#include <bits/stdc++.h>
using namespace std;

const int N = 1005;

int f[N][N];    // f[i][j] = độ dài đoạn chung toàn chữ số kết thúc ở a[i], b[j]

// Bỏ các chữ số 0 ở đầu
string bo_0(string s) {
    int p = 0;

    while (p + 1 < (int)s.size() && s[p] == '0')
        p++;

    return s.substr(p);
}

// So sánh giá trị hai xâu số đã bỏ số 0 ở đầu
bool lon_hon(string x, string y) {
    if (x.size() != y.size())
        return x.size() > y.size();

    return x > y;
}

int main() {
    string a, b;
    cin >> a >> b;

    int n = a.size(), m = b.size();
    a = " " + a;    // đánh chỉ số từ 1
    b = " " + b;

    string res = "";

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (a[i] == b[j] && isdigit(a[i])) {
                f[i][j] = f[i - 1][j - 1] + 1;

                // Chỉ xét đoạn không kéo dài thêm được nữa
                bool het = (i == n || j == m || a[i + 1] != b[j + 1] || !isdigit(a[i + 1]));

                if (het) {
                    string s = bo_0(a.substr(i - f[i][j] + 1, f[i][j]));

                    if (res == "" || lon_hon(s, res))
                        res = s;
                }
            }
        }
    }

    if (res == "")
        cout << -1 << '\n';
    else
        cout << res << '\n';

    return 0;
}
