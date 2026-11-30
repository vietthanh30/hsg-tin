# Chương 1. Các kỹ thuật cần lưu ý

*(Tương ứng mục "CÁC KỸ THUẬT CẦN LƯU Ý" trong cẩm nang: FDTHCN, CBXAUMAX, TONGDSN, TONGSN, FINDDIGIT)*

## 1.1. Nhập/xuất file
Xem [Phần 1 – Bài 1](../phan-1-kien-thuc/01-cau-truc-chuong-trinh-va-nhap-xuat.md). Mẫu chuẩn:

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    freopen("FDTHCN.INP", "r", stdin);
    freopen("FDTHCN.OUT", "w", stdout);
    long long a, b; cin >> a >> b;
    cout << a * b << "\n";      // diện tích hình chữ nhật
}
```

## 1.2. Đọc xâu với `getline` và `cin`

- `cin >> s` đọc **một từ** (dừng ở dấu cách/xuống dòng).
- `getline(cin, s)` đọc **cả dòng**. Sau `cin >> n` phải bỏ ký tự `'\n'` còn sót (`cin.ignore()` hoặc một `getline` rỗng).

Ví dụ (kiểu CBXAUMAX): cho n xâu, in xâu "lớn nhất" theo từ điển và xâu dài nhất:

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; cin >> n; cin.ignore();
    string s, mx = "", longest = "";
    for (int i = 0; i < n; i++) {
        getline(cin, s);
        if (s > mx) mx = s;
        if (s.size() > longest.size()) longest = s;
    }
    cout << mx << "\n" << longest << "\n";
}
```

## 1.3. Đọc input không biết số dòng (TONGDSN)

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    long long x, s = 0;
    while (cin >> x) s += x;
    cout << s << "\n";
}
```

## 1.4. Chuyển xâu chữ số thành số (TONGSN)

Khi xâu là một số ≤ 18 chữ số: `stoll(s)`. Tự cài đặt (dùng được cho cả xâu dài khi chỉ cần **lấy dư**):

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    string s = "12345678901234567890123";
    const long long MOD = 1000000007;
    long long r = 0;
    for (char c : s) r = (r * 10 + (c - '0')) % MOD;     // s mod MOD, s dài tùy ý
    cout << stoll("123456789012") + 1 << " " << r << "\n";
}
```

## 1.5. Chuyển số thành xâu (FINDDIGIT – chữ số thứ N của dãy 123456789101112…)

- Subtask nhỏ: ghép `to_string(i)` tới khi đủ N ký tự.
- Đầy đủ: nhóm theo số chữ số: 9 số có 1 chữ số, 90 số có 2 chữ số, 900 số có 3 chữ số…

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    long long n; cin >> n;                  // vị trí, đánh từ 1
    long long len = 1, cnt = 9, start = 1;
    while (n > len * cnt) { n -= len * cnt; len++; cnt *= 10; start *= 10; }
    long long num = start + (n - 1) / len;  // số chứa chữ số cần tìm
    cout << to_string(num)[(n - 1) % len] << "\n";
}
```

## 1.6. Độ phức tạp (chi phí) thuật toán
Xem bảng ở [Phần 1 – Bài 7](../phan-1-kien-thuc/07-do-phuc-tap-va-chien-thuat-thi.md). Nhớ: **10^8 phép/giây**.

---

## Bài tập
1. Đọc tới hết file các cặp (a, b), in a+b mỗi cặp một dòng.
2. Cho xâu S dài ≤ 10^5 là một số. Kiểm tra S chia hết cho 3, 4, 9, 11? *(tổng chữ số; 2 chữ số cuối; tổng xen kẽ)*
3. FINDDIGIT với N ≤ 10^18.
