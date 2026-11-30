// XCLN - Xâu chung lớn nhất (HSG9 Hà Nội 2017-2018, bài 3)
// Dạng 8: QHĐ xâu - xâu con chung liên tiếp (longest common substring).
// f[i][j] = độ dài đoạn chung dài nhất kết thúc tại X[i-1], Y[j-1] gồm toàn chữ số.
// Đoạn càng dài (khi đã bỏ số 0 ở đầu) thì giá trị càng lớn => ứng viên tại (i, j) là đoạn dài f[i][j].
// So sánh giá trị hai xâu số: bỏ số 0 đầu, so độ dài, rồi so từ điển.
// Độ phức tạp: O(|X| * |Y|) cộng chi phí so sánh.
#include <bits/stdc++.h>
using namespace std;
string strip(const string &s) {
    size_t p = s.find_first_not_of('0');
    return p == string::npos ? "0" : s.substr(p);
}
bool greaterNum(const string &a, const string &b) {   // a > b ? (đã strip)
    if (a.size() != b.size()) return a.size() > b.size();
    return a > b;
}
int main() {
    if (fopen("XCLN.INP", "r")) { freopen("XCLN.INP", "r", stdin); freopen("XCLN.OUT", "w", stdout); }
    string X, Y; cin >> X >> Y;
    int n = X.size(), m = Y.size();
    vector<vector<int>> f(n + 1, vector<int>(m + 1, 0));
    string best = "";
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++) {
            if (X[i - 1] == Y[j - 1] && isdigit(X[i - 1])) {
                f[i][j] = f[i - 1][j - 1] + 1;
                bool maximal = (i == n || j == m || X[i] != Y[j] || !isdigit(X[i]));
                if (maximal) {                          // chỉ xét đoạn không kéo dài thêm được
                    string cand = strip(X.substr(i - f[i][j], f[i][j]));
                    if (best.empty() || greaterNum(cand, best)) best = cand;
                }
            }
        }
    cout << (best.empty() ? "-1" : best) << "\n";   // đề không nói rõ trường hợp không có
}
