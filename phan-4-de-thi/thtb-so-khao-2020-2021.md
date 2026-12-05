# Đề thi Tin học trẻ bảng B – vòng sơ khảo, TP Hà Nội, năm học 2020 – 2021

## Tổng quan đề thi

| Bài | Tên bài | File chương trình | File input | File output | Điểm |
|---|---|---|---|---|---|
| 1 | Đếm trứng | EGGS.* | EGGS.INP | EGGS.OUT |  |
| 2 | Đoạn cân bằng | DCB.* | DCB.INP | DCB.OUT |  |

*Dấu \* được thay thế bởi PAS, CPP hoặc PY tương ứng với ngôn ngữ lập trình sử dụng.*

> Đề và code trích từ *Tuyển tập đề thi Tin 9* (chuyentin.pro). Code của sách giữ nguyên, chỗ sai đã sửa và có dòng ghi chú `sửa:`. Tự làm trước, hết giờ mới mở phần lời giải.

---

## Bài 1. EGGS – Đếm trứng

![Đề EGGS](de-goc/EGGS.png)

<details><summary>💡 Lời giải bài 1 (bấm để xem — tự làm trước!)</summary>

**Hướng giải:** mỗi khay 12 quả: in n × 12. n tới 10^9 nên kết quả tới 1,2·10^10, phải dùng `long long`.

**Code C++** ([EGGS.cpp](loi-giai/EGGS/EGGS.cpp)):

```cpp
// EGGS - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 190: Code c++
#include <bits/stdc++.h>

#define IOS ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);

using namespace std;
using ll = long long;

const int N = 1e5 + 5;
int a[N], cnt[N], cnt0[N];
ll s[N];
map <long long, int> M;

int main()
{
    IOS;
    // freopen("eggs.inp","r",stdin);
    // freopen("eggs.out","w",stdout);

    ll n;
    cin >> n;

    cout << n * 12;
}
```

Bộ test: [`loi-giai/EGGS/tests/`](loi-giai/EGGS/tests/) — chấm bài tự làm: `make cham BAI=EGGS`.

</details>

---

## Bài 2. DCB – Đoạn cân bằng

![Đề DCB](../phan-3-phan-dang-de/de-goc/DCB.png)

<details><summary>💡 Lời giải bài 2 (bấm để xem — tự làm trước!)</summary>

**Phân dạng:** bài [4.8](../phan-3-phan-dang-de/dang-04-dem-cong-don.md) trong Phần 3

Với mỗi phần tử, đếm số đoạn tổng 0 chứa nó (n ≤ 10^5).
**Hướng giải:** đoạn (l, r] tổng 0 ⇔ P[l] = P[r]. cnt(i) = Σ_v Left[v]·Right[v]; khi i tăng chỉ một chỉ số chuyển từ Right sang Left ⇒ cập nhật O(1). Subtask: O(n³) → O(n²).

**Code C++** ([DCB.cpp](../phan-3-phan-dang-de/loi-giai/DCB/DCB.cpp)):

```cpp
// DCB - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 193: code c++ 100
#include <bits/stdc++.h>
using namespace std;

#define ll long long
struct pt{
    ll gt, cs;
};
const int N=1e5+5;
int n, q, maxx;
int a[N];
ll b[N];    // sửa: bản gốc dùng int, số đoạn cân bằng chứa một phần tử tới ~n^2/4 = 2.5*10^9 tràn int
ll  g[N];
pt s[N];


void nhap(){
    cin>>n;
    for(int i=1;i<=n;++i) cin>>a[i];
}

bool ss(pt x,pt y){
    if(x.gt<y.gt) return true;
    if(x.gt>y.gt) return false;
    if(x.cs<y.cs) return true;
    return false;

}
void xuly()
{
    s[0].gt=0;s[0].cs=0;
    for(int i=1;i<=n;i++){
        s[i].gt=s[i-1].gt+a[i];
        s[i].cs=i;
    }
    sort(s,s+n+1,ss);

    // sửa: bản gốc duyệt mọi cặp trong cùng nhóm bằng vòng while(s[j].gt==s[i].gt) j--:
    // đọc ra ngoài mảng (j = -1) khi mọi tổng tiền tố bằng nhau, và O(n^2) khi dãy toàn 0.
    // Mỗi cặp (j, i) cùng nhóm cộng 1 tại cs_j + 1 và trừ 1 tại cs_i + 1, nên phần tử thứ k
    // trong nhóm (đã sort theo cs) được cộng (số phần tử sau nó) - (số phần tử trước nó). O(n).
    for(int i=0;i<=n;){
        int j=i;
        while(j<=n && s[j].gt==s[i].gt) j++;
        for(int k=i;k<j;k++) b[s[k].cs+1] += (j-1-k) - (k-i);
        i=j;
    }
    for(int i=1;i<=n;i++) b[i]=b[i-1]+b[i];
    for(int i=1;i<=n;i++) cout<<b[i]<<" ";

}



int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);

 //   freopen("b.inp", "r", stdin);
 //   freopen("b.out", "w", stdout);
    nhap();
    xuly();
}
```

Các bản subtask (C++): [DCB_sub1.cpp](../phan-3-phan-dang-de/loi-giai/DCB/DCB_sub1.cpp), [DCB_sub2.cpp](../phan-3-phan-dang-de/loi-giai/DCB/DCB_sub2.cpp).

Bộ test: [`../phan-3-phan-dang-de/loi-giai/DCB/tests/`](../phan-3-phan-dang-de/loi-giai/DCB/tests/) — chấm bài tự làm: `make cham BAI=DCB`.

</details>

— HẾT —
