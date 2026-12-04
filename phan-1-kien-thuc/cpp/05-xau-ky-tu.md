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
    int d = c - '0';              // chữ số -> số: 7
    char up = 'a' - 'a' + 'A';    // 'A'

    cout << d << ' ' << up << ' ' << (char)('a' + 2) << '\n';    // 7 A c

    // isdigit/isalpha trả về "khác 0" (không nhất thiết là 1) -> ép kiểu bool khi in
    cout << (bool)isdigit('5') << (bool)isalpha('x') << (bool)islower('Q') << '\n';    // 110

    cout << (char)toupper('q') << '\n';
    return 0;
}
```

## 3. Mẫu: tách các số trong xâu (bài MM1, DNA, SNTLN)

```cpp
#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    string s = "as00023dkrf23smk1asd23sam09aa9";

    s += '#';    // ký tự chặn cuối: đừng quên số ở cuối xâu!

    vector<ll> so;
    ll x = 0;
    bool co_so = false;

    for (char c : s) {
        if (isdigit(c)) {
            x = x * 10 + (c - '0');
            co_so = true;
        }
        else if (co_so) {
            so.push_back(x);
            x = 0;
            co_so = false;
        }
    }

    for (ll v : so)
        cout << v << ' ';    // 23 23 1 23 9 9

    cout << '\n';
    return 0;
}
```

## 4. Mẫu: đếm số lần xuất hiện không chồng nhau (bài ARN)

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    string s = "AUAUGXXAUGXGX", x = "AUGX";

    int d = 0;
    int k = s.find(x);

    while (k != -1) {
        d++;
        k = s.find(x, k + x.size());
    }

    cout << d << '\n';    // 2
    return 0;
}
```

## 5. Mẫu: xâu đối xứng, đảo xâu, đếm ký tự

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    string s = "abcba";

    string r = s;
    reverse(r.begin(), r.end());

    if (s == r)
        cout << "doi xung\n";
    else
        cout << "khong\n";

    // Mảng đếm chữ cái
    int cnt[26] = {};

    for (char c : s)
        cnt[c - 'a']++;

    for (int i = 0; i < 26; i++)
        if (cnt[i] > 0)
            cout << char('a' + i) << cnt[i] << ' ';

    cout << '\n';
    return 0;
}
```

## 6. Mẫu: các phép quay vòng (bài TIMXAU)

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    string x = "ABC";
    int k = 2;

    vector<string> rot;

    for (int i = 0; i < (int)x.size(); i++)
        rot.push_back(x.substr(i) + x.substr(0, i));

    sort(rot.begin(), rot.end());
    rot.erase(unique(rot.begin(), rot.end()), rot.end());    // bỏ trùng

    if (k <= (int)rot.size())
        cout << rot[k - 1] << '\n';    // BCA
    else
        cout << -1 << '\n';

    return 0;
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

`stringstream >>` tách từ và tự bỏ mọi dấu cách thừa; mỗi từ chuyển hết về chữ thường rồi viết hoa chữ đầu.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    string line;
    getline(cin, line);

    stringstream ss(line);
    string w, res = "";

    // >> tự bỏ mọi dấu cách thừa
    while (ss >> w) {
        for (int i = 0; i < (int)w.size(); i++)
            w[i] = tolower(w[i]);

        w[0] = toupper(w[0]);

        if (res != "")
            res += ' ';

        res += w;
    }

    cout << res << '\n';
    return 0;
}
```

</details>

<details><summary>Lời giải 5.2</summary>

Duyệt xâu, gom **các chữ số liên tiếp** thành `so` (bẫy: `11T` là 11 chữ T, không phải 1 + 1); gặp chữ cái thì thêm `so` ký tự bổ sung (A↔T, G↔C) rồi đặt lại `so = 0`.

```cpp
#include <bits/stdc++.h>
using namespace std;

char bo_sung(char x) {
    if (x == 'A') return 'T';
    if (x == 'T') return 'A';
    if (x == 'G') return 'C';
    return 'G';
}

int main() {
    string s;
    cin >> s;

    string ans = "";
    long long so = 0;

    for (char x : s) {
        if (isdigit(x)) {
            so = so * 10 + (x - '0');
        }
        else {
            ans.append(so, bo_sung(x));
            so = 0;
        }
    }

    cout << ans << '\n';
    return 0;
}
```

</details>

<details><summary>Lời giải 5.3</summary>

Tham lam: luôn cắt lần xuất hiện **sớm nhất**, rồi tìm tiếp từ sau đoạn vừa cắt. Cắt sớm nhất không bao giờ thiệt vì nó để lại phần còn lại dài nhất.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    string s, x;
    cin >> s >> x;

    int d = 0;
    int k = s.find(x);

    // Tham lam: cắt lần xuất hiện sớm nhất, tìm tiếp SAU đoạn vừa cắt
    while (k != -1) {
        d++;
        k = s.find(x, k + x.size());
    }

    cout << d << '\n';
    return 0;
}
```

</details>

<details><summary>Lời giải 5.4</summary>

Tập các phép quay của x trùng với tập các phép quay của s. Vậy sinh n phép quay của x, sắp xếp, bỏ trùng; s là xâu thứ k (nếu k lớn hơn số xâu khác nhau thì in −1). Input theo đề TIMXAU: dòng 1 là k, dòng 2 là x.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int k;
    string x;
    cin >> k >> x;

    // Các phép quay của x cũng chính là các phép quay của s
    vector<string> rot;

    for (int i = 0; i < (int)x.size(); i++)
        rot.push_back(x.substr(i) + x.substr(0, i));

    sort(rot.begin(), rot.end());
    rot.erase(unique(rot.begin(), rot.end()), rot.end());    // bỏ trùng

    if (k <= (int)rot.size())
        cout << rot[k - 1] << '\n';
    else
        cout << -1 << '\n';

    return 0;
}
```

</details>

<details><summary>Lời giải 5.5</summary>

Hai xâu là hoán vị của nhau khi và chỉ khi sắp xếp xong chúng giống nhau (hoặc mảng đếm 26 chữ cái giống nhau). Input: hai xâu trên hai dòng, in YES/NO.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    string a, b;
    cin >> a >> b;

    // Hai xâu là hoán vị của nhau <=> sắp xếp xong giống nhau
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());

    if (a == b)
        cout << "YES\n";
    else
        cout << "NO\n";

    return 0;
}
```

</details>

<details><summary>Lời giải 5.6</summary>

Thử từng xâu i làm xâu đích: mỗi vị trí k sai cần đúng 1 phép đổi với một xâu j ≠ i đang có ký tự đúng ở vị trí k; không có j như vậy thì i không dùng được. Lấy min; không xâu nào dùng được thì in −1. O(n²·d) ≤ 10^6.

```cpp
#include <bits/stdc++.h>
using namespace std;

string a[105];

int main() {
    int n;
    cin >> n;

    for (int i = 1; i <= n; i++)
        cin >> a[i];

    string s;
    cin >> s;

    int d = s.size();
    int ans = INT_MAX;

    // Thử xâu i làm xâu đích
    for (int i = 1; i <= n; i++) {
        int so_phep = 0;
        bool ok = true;

        for (int k = 0; k < d && ok; k++) {
            if (a[i][k] == s[k])
                continue;

            // Cần một xâu j khác i có ký tự đúng ở vị trí k
            bool co = false;

            for (int j = 1; j <= n; j++) {
                if (j != i && a[j][k] == s[k]) {
                    co = true;
                    break;
                }
            }

            if (co)
                so_phep++;
            else
                ok = false;
        }

        if (ok)
            ans = min(ans, so_phep);
    }

    if (ans == INT_MAX)
        cout << -1 << '\n';
    else
        cout << ans << '\n';

    return 0;
}
```

</details>
