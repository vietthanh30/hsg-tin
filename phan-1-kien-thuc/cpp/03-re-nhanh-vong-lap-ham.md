# Bài 3. Rẽ nhánh, vòng lặp, hàm, đệ quy

## 1. Rẽ nhánh

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    int d; cin >> d;
    if (d >= 9) cout << "Gioi\n";
    else if (d >= 7) cout << "Kha\n";
    else cout << "TB\n";

    // toán tử 3 ngôi: gọn cho các phép chọn đơn giản
    int a = 3, b = 7;
    int mx = (a > b) ? a : b;
    cout << mx << "\n";

    char c = 'A';
    switch (c) {                 // bài DNA: đổi nucleotide bổ sung
        case 'A': cout << 'T'; break;
        case 'T': cout << 'A'; break;
        case 'G': cout << 'C'; break;
        default:  cout << 'G';
    }
    cout << "\n";
}
```

## 2. Vòng lặp và tách chữ số

Tách chữ số là thao tác xuất hiện **rất nhiều** (MQSO, TONGCS1, TSDB, TIMSO6…).

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    long long n = 2019;
    int sum = 0, cnt = 0;
    long long rev = 0;
    for (long long t = n; t > 0; t /= 10) {
        int d = t % 10;          // chữ số hàng đơn vị
        sum += d; cnt++;
        rev = rev * 10 + d;      // số đảo ngược
    }
    cout << sum << " " << cnt << " " << rev << "\n";   // 12 4 9102
}
```

**Lưu ý:** `n = 0` có 1 chữ số nhưng vòng `for` trên cho `cnt = 0` → xử lý riêng.

## 3. Hàm

```cpp
#include <bits/stdc++.h>
using namespace std;

bool isPrime(long long n) {                // O(sqrt n)
    if (n < 2) return false;
    for (long long i = 2; i * i <= n; i++)
        if (n % i == 0) return false;
    return true;
}

void swapRef(int &a, int &b) {             // truyền tham chiếu: thay đổi biến gốc
    int t = a; a = b; b = t;
}

int digitSquareSum(long long n) {          // bài TSDB
    int s = 0;
    for (; n > 0; n /= 10) s += (n % 10) * (n % 10);
    return s;
}

int main() {
    int x = 1, y = 2;
    swapRef(x, y);
    cout << x << y << " " << isPrime(97) << "\n";
    long long n = 11;
    do n++; while (!isPrime(digitSquareSum(n)));   // số đặc biệt nhỏ nhất > 11
    cout << n << "\n";                             // 12
}
```

- Truyền `vector`/`string` lớn vào hàm: dùng `const vector<int> &a` để **không sao chép** (sao chép 10^6 phần tử mỗi lần gọi → TLE).

## 4. Đệ quy

```cpp
#include <bits/stdc++.h>
using namespace std;
long long gcdRec(long long a, long long b) { return b == 0 ? a : gcdRec(b, a % b); }
long long power(long long a, long long n, long long m) {   // a^n mod m, O(log n)
    if (n == 0) return 1 % m;
    long long h = power(a, n / 2, m);
    h = h * h % m;
    return (n % 2) ? h * (a % m) % m : h;
}
int main() {
    cout << gcdRec(30, 40) << " " << power(2, 10, 1000) << "\n";   // 10 24
}
```

> Đệ quy quá sâu (≥ 10^5 – 10^6 tầng, ví dụ DFS trên bảng 1000×1000) có thể tràn stack → dùng BFS/hàng đợi thay thế.

---

## Bài tập

**3.1.** Nhập n (n ≤ 10^18). In số chữ số, tổng chữ số, chữ số lớn nhất.

**3.2.** In mọi số nguyên tố trong đoạn [a, b] với b - a ≤ 1000, b ≤ 10^12.

**3.3. (TSDB – HSG 2018)** Số đặc biệt là số có tổng bình phương các chữ số là số nguyên tố. Tìm số đặc biệt nhỏ nhất lớn hơn n.

**3.4. (TICHDU – HSG 2016)** Tính tích các số trong đoạn [a, b] chia lấy dư cho c (b ≤ 10^4, c ≤ 10^9).

<details><summary>Lời giải 3.1</summary>

Tách chữ số bằng `% 10` và `/ 10`. Dùng `do-while` để n = 0 vẫn có 1 chữ số. In: số chữ số, tổng, chữ số lớn nhất.

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    long long n; cin >> n;          // 10^18 vừa long long
    int dem = 0, tong = 0, lon = 0;
    do {                            // do-while để n = 0 vẫn đếm được 1 chữ số
        int d = n % 10;
        dem++; tong += d; lon = max(lon, d);
        n /= 10;
    } while (n > 0);
    cout << dem << " " << tong << " " << lon << "\n";
}
```

</details>

<details><summary>Lời giải 3.2</summary>

Kiểm tra nguyên tố bằng cách thử ước lẻ tới √x. Đoạn chỉ có 1001 số, và hợp số dừng rất sớm, chỉ số nguyên tố (khoảng 40 số) mới chạy hết √x ≈ 10^6 bước → rất nhanh.

```cpp
#include <bits/stdc++.h>
using namespace std;
bool laNguyenTo(long long x) {
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (long long i = 3; i * i <= x; i += 2)   // chỉ thử ước lẻ tới √x (≤ 10^6)
        if (x % i == 0) return false;           // gặp ước là dừng ngay
    return true;
}
int main() {
    long long a, b; cin >> a >> b;
    for (long long x = a; x <= b; x++)
        if (laNguyenTo(x)) cout << x << " ";
    cout << "\n";
}
```

</details>

<details><summary>Lời giải 3.3</summary>

Duyệt x = n+1, n+2, … cho tới khi gặp số đặc biệt. Tổng bình phương chữ số ≤ 10·81 = 810 nên kiểm tra nguyên tố rất nhanh, và số đặc biệt xuất hiện dày nên chỉ cần vài bước.

```cpp
#include <bits/stdc++.h>
using namespace std;
bool laNguyenTo(int x) {
    if (x < 2) return false;
    for (int i = 2; i * i <= x; i++)
        if (x % i == 0) return false;
    return true;
}
bool dacBiet(long long x) {
    int s = 0;                      // tổng bình phương chữ số ≤ 10·81 = 810
    while (x > 0) { int d = x % 10; s += d * d; x /= 10; }
    return laNguyenTo(s);
}
int main() {
    long long n; cin >> n;
    long long x = n + 1;            // số đặc biệt rất dày nên vòng lặp dừng sau vài bước
    while (!dacBiet(x)) x++;
    cout << x << "\n";
}
```

</details>

<details><summary>Lời giải 3.4</summary>

Lấy dư sau **mỗi** phép nhân để số không vượt `long long`. `1 % c` để đúng cả khi c = 1.

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    long long a, b, c; cin >> a >> b >> c;
    long long r = 1 % c;
    for (long long i = a; i <= b; i++) r = r * (i % c) % c;   // r < 10^9, i%c < 10^9 -> tích < 10^18
    cout << r << "\n";
}
```

</details>
