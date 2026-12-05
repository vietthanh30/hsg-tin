# Đề thi Tin học trẻ bảng B – vòng sơ khảo, TP Hà Nội, năm học 2021 – 2022

## Tổng quan đề thi

| Bài | Tên bài | File chương trình | File input | File output | Điểm |
|---|---|---|---|---|---|
| 1 | Hỗn số | HONSO.* | HONSO.INP | HONSO.OUT |  |
| 2 | Tìm số | TIMSO3.* | TIMSO3.INP | TIMSO3.OUT |  |
| 3 | Chia mảng | CHIAMANG.* | CHIAMANG.INP | CHIAMANG.OUT |  |

*Dấu \* được thay thế bởi PAS, CPP hoặc PY tương ứng với ngôn ngữ lập trình sử dụng.*

> Đề và code trích từ *Tuyển tập đề thi Tin 9* (chuyentin.pro). Code của sách giữ nguyên, chỗ sai đã sửa và có dòng ghi chú `sửa:`. Tự làm trước, hết giờ mới mở phần lời giải.

---

## Bài 1. HONSO – Hỗn số

![Đề HONSO](../phan-3-phan-dang-de/de-goc/HONSO.png)

<details><summary>💡 Lời giải bài 1 (bấm để xem — tự làm trước!)</summary>

**Phân dạng:** bài [1.12](../phan-3-phan-dang-de/dang-01-co-ban.md) trong Phần 3

Từ 3 số nguyên tạo hỗn số a b/c (c ≠ 0) lớn nhất.
**Hướng giải:** thử 6 hoán vị, giá trị (a·c + b)/c, so sánh: tách mỗi phân số thành phần nguyên + phần dư (mẫu dương), so phần nguyên trước rồi mới nhân chéo phần dư (< 10^18, không tràn). Lời giải mẫu: [Phần 1 – Bài 6](../phan-1-kien-thuc/cpp/06-thu-vien-stl.md).

**Code C++** ([HONSO.cpp](../phan-3-phan-dang-de/loi-giai/HONSO/HONSO.cpp)):

```cpp
// HONSO - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 149: Code c++
#include<bits/stdc++.h>
using namespace std;
#define ll long long
// sửa: bản gốc dùng int (a*c tràn số khi các số tới 10^9) và so sánh bằng số thực.
// Bản sửa lưu phân số lớn nhất bt/bm (bm > 0) và so sánh chính xác bằng số nguyên.
ll bt,bm;
bool co=false;
ll a,b,c,a1,b1,c1;

// x/y > u/v ? (y, v > 0): so phần nguyên trước, rồi so phần dư (phần dư < 10^9 nên nhân không tràn)
bool lon_hon(ll x, ll y, ll u, ll v){
    ll q1=x/y, r1=x%y;
    if(r1<0) q1--, r1+=y;
    ll q2=u/v, r2=u%v;
    if(r2<0) q2--, r2+=v;
    if(q1!=q2) return q1>q2;
    return r1*v>r2*y;
}

void tinh(ll a, ll b, ll c){
    if(c==0) return;
    ll t=a*c+b, m=c;
    if(m<0) t=-t, m=-m;
    if(!co || lon_hon(t,m,bt,bm)){
        a1=a;b1=b;c1=c;
        bt=t;bm=m;co=true;
    }
}
int main(){

    cin>>a>>b>>c;
    tinh(a,b,c);
    tinh(a,c,b);
    tinh(b,a,c);
    tinh(b,c,a);
    tinh(c,a,b);
    tinh(c,b,a);
    if(!co) cout<<"-1";
    else cout<<a1<<" "<<b1<<" "<<c1;
}
```

**Code Python** ([HONSO.py](../phan-3-phan-dang-de/loi-giai/HONSO/HONSO.py)):

```python
# HONSO - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 150: code python
from fractions import Fraction


def tinh(a, b, c):
    global ka, kb, kc, maxkq
    if c == 0:
        return
    else:
        kq = Fraction(a * c + b, c)    # sửa: phân số chính xác thay cho phép chia số thực
        if maxkq is None or kq > maxkq:    # sửa: chưa có hỗn số nào thì nhận luôn
            ka = a
            kb = b
            kc = c
            maxkq = kq


x = int(input())
y = int(input())
z = int(input())
maxkq = None    # sửa: bản gốc lấy 0, sai khi mọi hỗn số đều <= 0
ka = 0
kb = 0
kc = 0
tinh(x, y, z)
tinh(x, z, y)
tinh(y, x, z)
tinh(y, z, x)
tinh(z, x, y)
tinh(z, y, x)
if maxkq is None:
    print(-1)
else:
    print(ka, kb, kc)
```

Bộ test: [`../phan-3-phan-dang-de/loi-giai/HONSO/tests/`](../phan-3-phan-dang-de/loi-giai/HONSO/tests/) — chấm bài tự làm: `make cham BAI=HONSO`.

</details>

---

## Bài 2. TIMSO3 – Tìm số

![Đề TIMSO3](../phan-3-phan-dang-de/de-goc/TIMSO3.png)

<details><summary>💡 Lời giải bài 2 (bấm để xem — tự làm trước!)</summary>

**Phân dạng:** bài [2.12](../phan-3-phan-dang-de/dang-02-so-hoc-chu-so.md) trong Phần 3

Đếm Y ≤ N (≤ 10^18) để X·Y chính phương (X ≤ 10^9).
**Hướng giải:** X = q²·f (f là tích các thừa số nguyên tố mũ lẻ) ⇒ Y = f·k² ⇒ đáp án ⌊√(N/f)⌋ (căn chính xác!). Subtask N < 10^6: thử mọi Y.

**Code C++** ([TIMSO3.cpp](../phan-3-phan-dang-de/loi-giai/TIMSO3/TIMSO3.cpp)):

```cpp
// TIMSO3 - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 151: Code, 2022 thtb hanoi sk
#include <bits/stdc++.h>

using namespace std;

#define ll long long
#define fi first
#define se second

ll n,x,base = 1;
void sol()
{
    cin >> n >> x;
    int i = 2;
    while(i <= sqrt(x))
    {
        int cnt = 0;
        while(x % i == 0){
            x = x / i;
            cnt ++;
        }
        if(cnt % 2 == 1) base *= i;
        i ++;
    }
    if(x > 1) base *= x;
    base = n / base;
    long long res = sqrt(base);
    cout << res;
}
signed main()
{
    ios_base :: sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    if(fopen("a.inp","r"))
    {
        freopen("a.inp","r",stdin);
        freopen("a.out","w",stdout);
    }
    int t = 1;
    while(t --> 0)
        sol();
}
```

Bộ test: [`../phan-3-phan-dang-de/loi-giai/TIMSO3/tests/`](../phan-3-phan-dang-de/loi-giai/TIMSO3/tests/) — chấm bài tự làm: `make cham BAI=TIMSO3`.

</details>

---

## Bài 3. CHIAMANG – Chia mảng

![Đề CHIAMANG](../phan-3-phan-dang-de/de-goc/CHIAMANG.png)

<details><summary>💡 Lời giải bài 3 (bấm để xem — tự làm trước!)</summary>

**Phân dạng:** bài [4.7](../phan-3-phan-dang-de/dang-04-dem-cong-don.md) trong Phần 3

Đếm đoạn con [l, r] "cân bằng": tồn tại x để tổng [l..x] = tổng [x..r] = 0 (phần tử x dùng chung).
**Hướng giải:** với tiền tố P: điều kiện ⇔ ∃x ∈ [l, r]: P[x] = P[l−1] **và** P[x−1] = P[r].
Subtask N ≤ 5000 (80%): cố định l, duyệt r tăng dần; mỗi khi gặp x với P[x] = P[l−1] thì thêm P[x−1] vào một `set`/đánh dấu; r hợp lệ nếu P[r] thuộc tập đó ⇒ O(N² log N). Đầy đủ cần đếm theo từng cặp giá trị với map + tránh đếm trùng.

**Code C++** ([CHIAMANG.cpp](../phan-3-phan-dang-de/loi-giai/CHIAMANG/CHIAMANG.cpp)):

```cpp
// CHIAMANG - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 154: Code:
#include<bits/stdc++.h>
using namespace std;

void fre() {
    if(fopen("CHIAMANG.inp", "r")) {
        freopen("CHIAMANG.inp", "r", stdin);
        freopen("CHIAMANG.out", "w", stdout);
    }
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
}

int n, a[100005], R[100005], L[100005];
long long pre[100005], suf[100005];
map<long long, int> mp;
map<pair<long long, long long>, int> pos;

void read() {
    cin >> n;
    for(int i = 1; i <= n; ++i)
        cin >> a[i];
}

void solve() {
    mp[0] = 1;
    for(int i = 1; i <= n; ++i) {
        pre[i] = pre[i - 1] + a[i];
        L[i] = mp[pre[i]];
        ++mp[pre[i]];
    }
    mp.clear();
    mp[0] = 1;
    for(int i = n; i >= 1; --i) {
        suf[i] = suf[i + 1] + a[i];
        R[i] = mp[suf[i]];
        ++mp[suf[i]];
    }
    long long res = 0;
    for(int i = 1; i <= n; ++i) {
        int j = pos[{pre[i], suf[i]}];
        res += 1LL * (L[i] - L[j]) * R[i];
        pos[{pre[i], suf[i]}] = i;
    }
    cout << res;
}

int main() {   // sửa: bản gốc thiếu kiểu int (g++ báo lỗi)
    fre();
    read();
    solve();
}
```

Các bản subtask (C++): [CHIAMANG_sub1.cpp](../phan-3-phan-dang-de/loi-giai/CHIAMANG/CHIAMANG_sub1.cpp).

Bộ test: [`../phan-3-phan-dang-de/loi-giai/CHIAMANG/tests/`](../phan-3-phan-dang-de/loi-giai/CHIAMANG/tests/) — chấm bài tự làm: `make cham BAI=CHIAMANG`.

</details>

— HẾT —
