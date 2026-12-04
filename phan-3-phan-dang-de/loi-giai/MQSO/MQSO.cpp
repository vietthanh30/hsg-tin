#include <bits/stdc++.h>
using namespace std;

bool hong[10];

// Kiểm tra x có chứa chữ số hỏng hay không
bool doc_duoc(int x) {
    while (x > 0) {
        if (hong[x % 10])
            return false;
        x /= 10;
    }
    return true;
}

int main() {
    int n;
    cin >> n;

    // Dòng 2 có thể rỗng (không có chữ số hỏng) nên đọc bằng getline
    string s;
    getline(cin, s);
    getline(cin, s);

    for (char c : s)
        if (isdigit(c))
            hong[c - '0'] = true;

    int ans = 0;

    for (int i = 1; i <= n; i++)
        if (doc_duoc(i))
            ans++;

    cout << ans << '\n';
    return 0;
}
