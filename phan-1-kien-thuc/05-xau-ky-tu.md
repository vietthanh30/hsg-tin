# Bài 5. Xâu ký tự (string)

Bài 2 của đề Hà Nội thường là bài xâu: DNA (2025), MM (2023), ARN (2022), SNTLN (2020), CX (2019)…

## 1. Các thao tác cần thuộc

| Thao tác | Code | Độ phức tạp |
|---|---|---|
| độ dài | `s.size()` | O(1) |
| truy cập | `s[i]` (0 … n-1) | O(1) |
| nối | `s += t; s += 'c';` | O(|t|) |
| xâu con | `s.substr(pos, len)` | O(len) |
| tìm | `s.find(t, from)` → vị trí hoặc `string::npos` | O(n·|t|) |
| xóa / chèn | `s.erase(pos, len)`, `s.insert(pos, t)` | O(n) |
| đảo | `reverse(s.begin(), s.end())` | O(n) |
| so sánh từ điển | `s < t` | O(n) |
| số → xâu | `to_string(x)` | |
| xâu → số | `stoi(s)`, `stoll(s)` | |
| lặp k lần | `string(k, 'a')`, `res.append(k, c)` | |

## 2. Ký tự và mã ASCII

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    char c = '7';
    int d = c - '0';                 // chữ số -> số: 7
    char up = 'a' - 'a' + 'A';       // 'A'
    cout << d << " " << up << " " << (char)('a' + 2) << "\n";   // 7 A c
    // isdigit/isalpha trả về "khác 0" (không nhất thiết là 1) -> ép kiểu bool khi in
    cout << (bool)isdigit('5') << (bool)isalpha('x') << (bool)islower('Q') << "\n";   // 110
    cout << (char)toupper('q') << "\n";
}
```

## 3. Mẫu: tách các số trong xâu (bài MM1, DNA, SNTLN)

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    string s = "as00023dkrf23smk1asd23sam09aa9";
    vector<long long> nums;
    long long cur = 0; bool in = false;
    for (char c : s) {
        if (isdigit(c)) { cur = cur * 10 + (c - '0'); in = true; }
        else if (in) { nums.push_back(cur); cur = 0; in = false; }
    }
    if (in) nums.push_back(cur);              // đừng quên số ở cuối xâu!
    for (auto x : nums) cout << x << " ";     // 23 23 1 23 9 9
    cout << "\n";
}
```

## 4. Mẫu: đếm số lần xuất hiện không chồng nhau (bài ARN)

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    string s = "AUAUGXXAUGXGX", x = "AUGX";
    int cnt = 0;
    for (size_t p = s.find(x); p != string::npos; p = s.find(x, p + x.size())) cnt++;
    cout << cnt << "\n";   // 2
}
```

## 5. Mẫu: xâu đối xứng, đảo xâu, đếm ký tự

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    string s = "abcba";
    string r(s.rbegin(), s.rend());
    cout << (s == r ? "doi xung" : "khong") << "\n";

    int cnt[26] = {};
    for (char c : s) cnt[c - 'a']++;            // mảng đếm chữ cái
    for (int i = 0; i < 26; i++) if (cnt[i]) cout << char('a' + i) << cnt[i] << " ";
    cout << "\n";
}
```

## 6. Mẫu: các phép quay vòng (bài TIMXAU)

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    string x = "ABC"; int k = 2;
    vector<string> rot;
    for (size_t i = 0; i < x.size(); i++) rot.push_back(x.substr(i) + x.substr(0, i));
    sort(rot.begin(), rot.end());
    rot.erase(unique(rot.begin(), rot.end()), rot.end());   // bỏ trùng
    cout << (k <= (int)rot.size() ? rot[k - 1] : "-1") << "\n";   // BCA
}
```

---

## Bài tập

**5.1.** Chuẩn hóa xâu họ tên: xóa dấu cách thừa, viết hoa chữ cái đầu mỗi từ.

**5.2. (DNA – HSG 2025)** Giải nén xâu `3A1C2A` → `AAACAA` rồi in mạch bổ sung. *Bẫy: số lần lặp có thể ≥ 10.*

**5.3. (ARN – HSG 2022)** Đếm số lần cắt được xâu X khỏi xâu S (không chồng nhau).

**5.4. (TIMXAU – HSG 2016)** Cho x và k, tìm s (xem mục 6).

**5.5.** Kiểm tra hai xâu có phải hoán vị của nhau (anagram) không.

**5.6. (BDXKT – HSG 2017)** n xâu cùng độ dài d, phép đổi chỗ ký tự thứ k của hai xâu. Tìm số phép ít nhất để một xâu trở thành xâu mẫu s. *Gợi ý: với mỗi xâu ứng viên i, mỗi vị trí k sai cần đúng 1 phép đổi với một xâu j có ký tự đúng ở vị trí k; nếu không có xâu như vậy thì i không làm được.*

<details><summary>Lời giải 5.1</summary>

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    string line; getline(cin, line);
    stringstream ss(line);
    string w, res;
    while (ss >> w) {                 // >> tự bỏ mọi dấu cách
        for (auto &c : w) c = tolower(c);
        w[0] = toupper(w[0]);
        if (!res.empty()) res += ' ';
        res += w;
    }
    cout << res << "\n";
}
```
</details>

<details><summary>Lời giải 5.6</summary>

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; cin >> n;
    vector<string> s(n); for (auto &x : s) cin >> x;
    string t; cin >> t;
    int d = t.size(), best = INT_MAX;
    for (int i = 0; i < n; i++) {
        int ops = 0; bool ok = true;
        for (int k = 0; k < d && ok; k++) {
            if (s[i][k] == t[k]) continue;
            bool found = false;
            for (int j = 0; j < n; j++) if (j != i && s[j][k] == t[k]) { found = true; break; }
            if (found) ops++; else ok = false;
        }
        if (ok) best = min(best, ops);
    }
    cout << (best == INT_MAX ? -1 : best) << "\n";
}
```
</details>
