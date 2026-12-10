// TONGHV - code trong "Cẩm nang thuật toán" (Phần 2, 03-cong-thuc-toan-hoc), bỏ freopen
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    // Sắp xếp để bắt đầu từ hoán vị nhỏ nhất
    sort(s.begin(), s.end());

    long long total = 0;

    do {
        if (s[0] == '0')    // sửa: hoán vị có chữ số 0 đứng đầu không còn n chữ số, không tính
            continue;
        long long val = 0;
        for (char c : s) {
            val = val * 10 + (c - '0');
        }
        total += val;
    } while (next_permutation(s.begin(), s.end()));

    cout << total;
    return 0;
}
