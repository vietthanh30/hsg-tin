// CX - Chọn xâu (HSG9 Hà Nội 2018-2019, bài 3)
// Dạng 5: Tham lam trên xâu - xâu con chung (không liên tiếp) có thứ tự từ điển lớn nhất.
// Lặp: chọn ký tự lớn nhất c ('z' -> 'a') còn xuất hiện ở cả phần còn lại của S1 và S2,
//   lấy lần xuất hiện SỚM NHẤT ở mỗi xâu (để phần còn lại dài nhất), nối c vào đáp án.
// Đúng vì: ký tự đầu lớn hơn thì xâu lớn hơn; cùng tiền tố thì xâu dài hơn lớn hơn.
// Độ phức tạp: O(26 * (|S1| + |S2|) * |đáp án|) - rất nhỏ.
#include <bits/stdc++.h>
using namespace std;
int main() {
    if (fopen("CX.INP", "r")) { freopen("CX.INP", "r", stdin); freopen("CX.OUT", "w", stdout); }
    string a, b; cin >> a >> b;
    string res; size_t i = 0, j = 0;
    while (true) {
        bool found = false;
        for (char c = 'z'; c >= 'a'; c--) {
            size_t p = a.find(c, i), q = b.find(c, j);
            if (p != string::npos && q != string::npos) {
                res += c; i = p + 1; j = q + 1; found = true; break;
            }
        }
        if (!found) break;
    }
    cout << (res.empty() ? "-1" : res) << "\n";
}
