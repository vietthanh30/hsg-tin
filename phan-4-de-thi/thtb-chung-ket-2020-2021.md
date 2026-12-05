# Đề thi Tin học trẻ bảng B – vòng chung kết, TP Hà Nội, năm học 2020 – 2021

## Tổng quan đề thi

| Bài | Tên bài | File chương trình | File input | File output | Điểm |
|---|---|---|---|---|---|
| 1 | Ghép hình | PUZZLE.* | PUZZLE.INP | PUZZLE.OUT |  |
| 2 | Robot tặng quà | GROBOT.* | GROBOT.INP | GROBOT.OUT |  |

*Dấu \* được thay thế bởi PAS, CPP hoặc PY tương ứng với ngôn ngữ lập trình sử dụng.*

> Đề và code trích từ *Tuyển tập đề thi Tin 9* (chuyentin.pro). Code của sách giữ nguyên, chỗ sai đã sửa và có dòng ghi chú `sửa:`. Tự làm trước, hết giờ mới mở phần lời giải.

---

## Bài 1. PUZZLE – Ghép hình

![Đề PUZZLE](../phan-3-phan-dang-de/de-goc/PUZZLE.png)

<details><summary>💡 Lời giải bài 1 (bấm để xem — tự làm trước!)</summary>

**Phân dạng:** bài [1.13](../phan-3-phan-dang-de/dang-01-co-ban.md) trong Phần 3

Ghép 3 hình chữ nhật thành hình chữ nhật lớn (không chồng), in ⌊đường chéo⌋ lớn nhất hoặc −1.
**Hướng giải:** vét: 3! thứ tự × 2³ cách xoay × 2 kiểu ghép: (1) cả 3 xếp thành hàng cùng chiều cao; (2) hai hình xếp chồng cùng chiều rộng, đặt cạnh hình thứ ba có chiều cao bằng tổng. Cạnh tới 2·10^9 ⇒ cạnh lớn tới 6·10^9, bình phương tới 3,6·10^19 > `long long`. Không dùng số thực hay `__int128`: chặt nhị phân r trong [W, W + H], kiểm tra r² ≤ W² + H² ⇔ (r − W)(r + W) ≤ H² bằng phép chia (H² ≤ 4·10^18 vừa `long long`).

**Code C++** ([PUZZLE.cpp](../phan-3-phan-dang-de/loi-giai/PUZZLE/PUZZLE.cpp)):

```cpp
// PUZZLE - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 198: code mẫu
#include<bits/stdc++.h>
using namespace std;
#define ll long long



ll a[4],b[4],res=-1,c;

// sửa: bản gốc tính int(sqrt(...)): bình phương tổng cạnh tới 3.6*10^19 tràn long long, và ép kiểu int.
// Bản sửa tính phần nguyên căn(W^2 + H^2) bằng chặt nhị phân, so sánh (r - W)(r + W) <= H^2
// bằng phép chia để không tràn số (H là một cạnh nên H^2 <= 4*10^18).
bool khong_vuot(ll r, ll W, ll H){
    if(r==W) return true;
    return r+W <= H*H/(r-W);
}
ll duong_cheo(ll W, ll H){
    ll l=W, r=W+H;
    while(l<r){
        ll mid=l+(r-l+1)/2;
        if(khong_vuot(mid,W,H)) l=mid;
        else r=mid-1;
    }
    return l;
}
void xuat()
{
    for(int i=1;i<=3;i++)
        cout<<a[i]<<" "<<b[i]<<endl;
    cout<<c<<endl;
}
void check(ll x,ll y,ll z)
{
    ll c=-1;
    if(a[x]==a[y]+a[z]&&b[y]==b[z])
    {
        c=duong_cheo(b[x]+b[z],a[x]);    // sửa: bản gốc c=int(sqrt(a[x]*a[x]+(b[x]+b[z])*(b[x]+b[z])));
      //  xuat();

    }
    res=max(res,c);
}
int main ()
{
    // freopen("ghephinh.inp","r",stdin);
    // freopen("ghephinh.out","w",stdout);
    cin>>a[1]>>b[1];
    cin>>a[2]>>b[2];
    cin>>a[3]>>b[3];
    for(int i=1;i<=2;i++)
    {
        for(int j=1;j<=2;j++)
        {
            for(int k=1;k<=2;k++)
            {
                if(a[1]==a[2]&&a[2]==a[3])
                {
                    c=duong_cheo(b[1]+b[2]+b[3],a[1]);    // sửa: bản gốc c=int(sqrt(a[1]*a[1]+(b[1]+b[2]+b[3])*((b[1]+b[2]+b[3]))));
                //    xuat();
                    res=max(res,c);
                }
                else
                {
                    check(1,2,3);
                    check(2,1,3);
                    check(3,1,2);
                }
                swap(a[3],b[3]);
            }
            swap(a[2],b[2]);
        }
        swap(a[1],b[1]);
    }
    cout<<res;
}
```

**Code Python** ([PUZZLE.py](../phan-3-phan-dang-de/loi-giai/PUZZLE/PUZZLE.py)):

```python
from math import isqrt
from itertools import permutations

R = [tuple(map(int, input().split())) for _ in range(3)]

ans = -1

# Thử mọi thứ tự và mọi cách xoay của 3 hình
for p in permutations(range(3)):
    for mask in range(8):
        w = [0] * 3
        h = [0] * 3

        for i in range(3):
            a, b = R[p[i]]

            if (mask >> i) & 1:
                a, b = b, a

            w[i] = a
            h[i] = b

        # Kiểu 1: ba hình xếp thành một hàng, cùng chiều cao
        if h[0] == h[1] == h[2]:
            ans = max(ans, isqrt((w[0] + w[1] + w[2]) ** 2 + h[0] ** 2))

        # Kiểu 2: hình 0 đứng riêng, hình 1 và 2 chồng lên nhau
        if w[1] == w[2] and h[1] + h[2] == h[0]:
            ans = max(ans, isqrt((w[0] + w[1]) ** 2 + h[0] ** 2))

print(ans)
```

Bộ test: [`../phan-3-phan-dang-de/loi-giai/PUZZLE/tests/`](../phan-3-phan-dang-de/loi-giai/PUZZLE/tests/) — chấm bài tự làm: `make cham BAI=PUZZLE`.

</details>

---

## Bài 2. GROBOT – Robot tặng quà

![Đề GROBOT](../phan-3-phan-dang-de/de-goc/GROBOT.png)

<details><summary>💡 Lời giải bài 2 (bấm để xem — tự làm trước!)</summary>

**Phân dạng:** bài [2.14](../phan-3-phan-dang-de/dang-02-so-hoc-chu-so.md) trong Phần 3

Chọn bước nhảy d > 1, robot từ 0 tới được a ⇔ d | a. Tối đa số bạn được quà (T bộ test, tổng n ≤ 10^6, |a| ≤ 10^6).
**Hướng giải:** chỉ cần xét d nguyên tố (ước nguyên tố của d cũng chia hết a). Sàng SPF một lần, mỗi |a| ≠ 0 tăng `cnt[p]` cho từng ước nguyên tố phân biệt; đáp án = (#a = 0) + max cnt. Nhớ dọn `cnt` sau mỗi test (chỉ dọn những p đã dùng).

**Code C++** ([GROBOT.cpp](../phan-3-phan-dang-de/loi-giai/GROBOT/GROBOT.cpp)):

```cpp
// GROBOT - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 201: code c mẫu
#include <bits/stdc++.h>
using namespace std;
#define ll long long

long long n,maxx;
int d[int(1e6)+5];    // sửa: bản gốc 10^6 phần tử, vòng xoá d[i] với i = maxx = 10^6 ghi ra ngoài mảng

void pt_tsnt(int n)
{
    int i=2;
    while(i<=int(sqrt(n)))
    {
        if(n%i==0) d[i]++;
        while (n % i == 0)
        {
            n=n/i;

        }
        i++;
    }
    if(n>1) d[n]++;
}

void giai()
{
    ll x, so0=0;
    cin>>n;
    for(int i=1;i<=n;i++)
    {
        cin>>x;
        x=abs(x);
        if(x==0) so0++;    // sửa: bạn đứng ở vị trí 0 luôn được quà
        if(x>maxx) maxx=x;
        pt_tsnt(x);
    }
  // for(int i=1;i<=maxx;i++)
  //  cout<<i<<" "<<d[i]<<endl;
    ll ma=0;
    for(int i=1;i<=maxx;i++)
    {
        if(d[i]>ma) ma=d[i];
    }
    cout<<ma+so0<<endl;
    for(int i=1;i<=maxx;i++) d[i]=0;
}
int main()
{
     ios_base::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    // freopen("grobot.inp","r",stdin);
    // freopen("grobot.out","w",stdout);
    ll t;
    cin>>t;
    for(int i=1;i<=t;i++) giai();
}
```

Bộ test: [`../phan-3-phan-dang-de/loi-giai/GROBOT/tests/`](../phan-3-phan-dang-de/loi-giai/GROBOT/tests/) — chấm bài tự làm: `make cham BAI=GROBOT`.

</details>

— HẾT —
