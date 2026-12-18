# IX. SORT – TÌM KIẾM NHỊ PHÂN

> Bản gốc: [thuat_toan_NQV.pdf – trang 70](../thuat_toan_NQV.pdf#page=73)

## 1. Sort tăng

> **Công dụng**: giúp sắp xếp 1 dãy phần tử (số, xâu) theo thứ tự tăng dần.
> **Tốc độ**: Nlog(N), sắp xếp được dãy 10⁶ phần tử
> **Ý tưởng**: dùng lệnh sort trong C++

### Bài 45. SORTTANG – Sắp xếp tăng

Cho 1 dãy **N** số nguyên **a₁, a₂, …, a_N** và số nguyên dương **K.**

**Yêu cầu**: Sắp xếp dãy số tăng dần (phần tử sau ≥ phần tử trước) và cho biết giá trị phần tử thứ **K** của dãy sau khi sắp xếp.

**Input**
- Dòng đầu ghi 2 số nguyên dương **N** và **K (N ≤ 10⁶; 1 ≤ K ≤ N)**
- Dòng thứ hai ghi **N** số nguyên **a₁, a₂, …, a_N (|aᵢ| ≤ 10⁹)**

**Output:** Ghi giá trị của phần tử thứ **K** trong dãy sau khi sắp xếp

**Giới hạn:**
- 50% test có **N <= 1000**
- 50% test không ràng buộc gì thêm

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 11 4<br>6 -2 3 -1 4 -1 3 -1 0 5 4 | -1 | Dãy sau khi sắp xếp<br>-2 -1 -1 <u>**-1**</u> 0 3 3 4 4 5 6 |

**Giải**

video sorttang c https://youtu.be/5p9dPB0sB68

Dùng hàm **sort(a + 1, a + 1 + n)** để sắp xếp dãy **a₁, a₂, …, a_N** tăng dần.

Dùng hàm **sort(a + 0, a + 0 + n)** để sắp xếp dãy **a₀, a₂, …, a_N₋₁** tăng dần.

**code c++**

```cpp
int a[1000005];
…
cin>>n>>k;
for(int i = 1; i <= n; i++)
     cin>>a[i];
sort(a + 1, a + 1 + n);
cout<<a[k];
```

## 2. Sort giảm

> **Công dụng**: giúp sắp xếp 1 dãy phần tử (số, xâu) theo thứ tự giảm dần.
> **Tốc độ**: Nlog(N), sắp xếp được dãy 10⁶ phần tử
> **Ý tưởng**: dùng lệnh sort trong C++

### Bài 46. SORTGIAM – Sắp xếp giảm

Cho 1 dãy **N** số nguyên **a₁, a₂, …, a_N** và số nguyên dương **K.**

Yêu cầu: **Sắp xếp dãy số giảm dần (phần tử sau ≤ phần tử trước) và cho biết giá trị phần tử thứ K của dãy**

**Input**
- Dòng đầu ghi 2 số nguyên dương n và k (n ≤ 10⁶; 1 ≤ K ≤ N)
- Dòng thứ hai ghi n số nguyên a1, a2, …, an (|aᵢ| ≤ 10⁹)

**Output:** Ghi giá trị của phần tử thứ K trong dãy sau khi sắp xếp

**Giới hạn:**
- 75% test có n ≤ 10³
- 25% test có n ≤ 10⁶.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 11 4<br>6 -2 3 -1 4 -1 3 -1 0 5 4 | 4 | Dãy sau khi sắp xếp<br>6 5 4 <u>**4**</u> 3 3 0 -1 -1 -1 -2 |

**giải**

video sortgiam c https://youtu.be/J3xxfKJH8D0

sub 1

dùng thuật toán nổi bọt, bubble sort

sub 2

dùng thuật toán quicksort

dùng hàm sort(), kết hợp với hàm tiêu chí sắp xếp

**code c++**

```cpp
bool cmp(long long x, long long y){
     if(x > y) return true;
     return false;
}

int main(){
     cin>>n>>k;
     for(int i = 1; ≤ n; i++)
          cin>>a[i];
     sort(a + 1, a + 1 + n, cmp);
     cout<<a[k];
}
```

## 3. Sort theo khóa

### Bài 47. CHON – Chọn đội tuyển

Trường THPT XYZ cần chọn 3 học sinh để lập đội tuyển tham dự kỳ thi Tin học trẻ tỉnh Đồng Nai năm 2013. Cho một danh sách gồm **n** học sinh, mỗi học sinh có các thông tin sau:
- Số thứ tự.
- Họ tên: là một xâu kí tự độ dài không quá **30**.
- Điểm toán, điểm tin: là số nguyên trong đoạn từ **0** đến **10.**

Các học sinh được đánh giá theo các tiêu chí như sau:
- Chọn các học sinh có tổng (điểm toán + điểm tin) cao nhất.
- Nếu có nhiều học sinh có tổng (điểm toán + điểm tin) bằng nhau, thì chọn học sinh có điểm tin cao hơn.
- Nếu có nhiều học sinh có tổng (điểm toán + điểm tin) bằng nhau và có điểm tin bằng nhau, thì chọn học sinh có số thứ tự nhỏ hơn.

**Yêu cầu**: Hãy chọn ra 3 học sinh giỏi nhất, giỏi nhì, giỏi ba trong **n** học sinh để lập đội tuyển.

**Input**:
- Dòng đầu tiên là số **n (3 ≤ n ≤ 10⁶).**
- N nhóm dòng sau là thông tin của n học sinh theo số thứ tự từ 1 đến n. Thông tin mỗi học sinh ghi trên 2 dòng
  - Dòng 1: họ tên
  - Dòng 2: điểm toán và điểm tin cách nhau một khoảng trắng.

**Output**: ghi thông tin 3 học sinh được chọn theo thứ tự giỏi nhất, giỏi nhì, giỏi ba. Mỗi thông tin của học sinh được mô tả trên 2 dòng:
- Dòng 1: số thứ tự của học sinh đó
- Dòng 2: họ tên của học sinh đó.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 4<br>Nguyen Van A<br>6 7<br>Tran Thi B<br>5 8<br>Lam Tam C<br>5 9<br>Trieu D<br>6 7 | 3<br>Lam Tam C<br>2<br>Tran Thi B<br>1<br>Nguyen Van A | học sinh Lam Tam C (có số thứ tự là 3) có tổng (điểm Toán + điểm Tin) = 14 cao nhất trong các học sinh nên là học sinh giỏi nhất. 3 học sinh còn lại đều có tổng (điểm Toán + điểm Tin) = 13, nhưng học sinh Trần Thị B (số thứ tự 2) có điểm Tin = 8 cao nhất nên là học sinh giỏi thứ nhì, hai học sinh còn lại có cùng điểm Tin = 7, ta chọn học sinh Nguyen Van A vì có số thứ tự bằng 1 nhỏ hơn số thự tự của học sinh Trieu D (có số thứ tự bằng 4) |

**giải c++**

Cách 1 https://youtu.be/muIQl0nzjG8

Cách 2 https://youtu.be/Ff4KxrtSBv0

**Kiểu dữ liệu Struct (cấu trúc)**: dùng để lưu giá trị của đối tượng có nhiều thông tin.

Xây dựng kiểu dữ liệu tên **hs** để lưu dữ liệu của học sinh

```cpp
struct hs{
    string ht;
    int to,ti,stt;
};
```

![biến hs x](../hinh/chon-struct.png)

```cpp
hs a[1000005];

void nhap(){
    cin >> n;
    string s;
    getline(cin,s); // xuong dong
    for(int i=1; i<=n; i++){
        getline(cin,a[i].ht);
        cin >> a[i].to >> a[i].ti;
        a[i].stt=i;
        getline(cin,s); // xuong dong
    }
}
```

**Thuật toán 1**: sort các học sinh theo độ ưu tiên (tốt) giảm dần, lấy 3 học sinh đầu tiên.

\* Không thể ghi a[j] < a[j+1]

Xây dựng hàm để so sánh 2 học sinh, học sinh ***x*** lớn hơn học sinh ***y*** tức là ưu tiên chọn x hơn.

```cpp
bool ss(hs x, hs y){
    if((x.to+x.ti)>(y.to+y.ti)) return true;
    if((x.to+x.ti)<(y.to+y.ti)) return false;
    if(x.ti>y.ti) return true;
    if(x.ti<y.ti) return false;
    if(x.stt<y.stt) return true;
    if(x.stt>y.stt) return false;
    return true;
}
```

**code c mẫu, xài hàm**

```cpp
#include <bits/stdc++.h>
#define MAX 1000006
using namespace std;

struct hs
{
    string ht;
    int to,ti,stt;
};

hs a[MAX];
int n;
void nhap()
{
    cin >> n;
    string s;
    getline(cin,s);
    for(int i=1; i<=n; i++)
    {
        getline(cin,a[i].ht);
        cin >> a[i].to >> a[i].ti;
        a[i].stt=i;
        getline(cin,s);
    }
}
bool ss(hs x, hs y)
{
    if((x.to+x.ti)>(y.to+y.ti)) return true;
    if((x.to+x.ti)<(y.to+y.ti)) return false;
    if(x.ti>y.ti) return true;
    if(x.ti<y.ti) return false;
    if(x.stt<y.stt) return true;
    if(x.stt>y.stt) return false;
    return true;
}
void giai ()
{
    sort(a+1,a+1+n,ss);
    cout<<a[1].stt<<endl; cout<<a[1].ht<<endl;
    cout<<a[2].stt<<endl; cout<<a[2].ht<<endl;
    cout<<a[3].stt<<endl; cout<<a[3].ht<<endl;
}
int main ()
{
    ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    freopen("CHON.inp","r",stdin);
    freopen("CHON.out","w",stdout);
    nhap();
    giai();
}
```

## 4. Tìm kiếm nhị phân trên dãy phần tử đã sắp xếp

> **Công dụng**: tìm nhanh phần tử trong 1 dãy đã sắp xếp thỏa điều kiện nào đó.
> **Chi phí**: log(N)

### Bài 48. XUATHIEN – Xuất hiện

Cho dãy **a** có **m** số nguyên **a₁, a₂, …, aₘ**. Dãy **b** có **n** số nguyên **b₁, b₂, …, bₙ**. Cho biết có bao nhiêu phần tử trong dãy **a** có xuất hiện trong dãy **b**.

**Input**
- Dòng đầu gồm 2 số **m, n (0 < m, n ≤ 10⁵)**
- **m** dòng tiếp theo, dòng thứ **i** là số nguyên **aᵢ (|aᵢ| ≤ 10⁹)**
- **n** dòng tiếp theo, dòng thứ **i** là số nguyên **bᵢ (|bᵢ| ≤ 10⁹; b₁ ≤ b₂ ≤ ... ≤ bₙ)**

**Output**: Số lượng phần tử trong dãy **a** xuất hiện trong **b.**

**Giới hạn**: 75% test có **m, n ≤ 10³.**

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 3 5<br>1<br>2<br>3<br>1<br>3<br>3<br>4<br>5 | 2 | các số nguyên 1, 3 của dãy a có xuất hiện trong dãy b. |

**Giải sort, bs**

https://www.youtube.com/watch?v=DAlcjsT5F1E (phút 16 trở đi)

sub 1: (tìm kiếm tuần tự)

lấy từng phần tử a[i] trong dãy a,

&nbsp;&nbsp;&nbsp;&nbsp;dùng tìm kiếm tuần tự để kiểm tra có xuất hiện trong b hay không?

```cpp
for(int i = 1; i ≤ m; i++)
     d = 0;
     for(int j = 1;j ≤ n; j++)
          if(b[j] == a[i]) d++;
     if(d > 0) res++;
```

<u>**sub 2: (tìm kiếm nhị phân)**</u>

<u>**Thuật toán**</u>

Sort b[] không giảm.

Duyệt a[], thực hiện tìm kiếm nhị phân từng phần tử a[i] trên mảng b[]

<u>**Cài đặt**</u>

![mảng b đã sắp xếp](../hinh/xuathien-bs.png)

a[i] = 5

Ta viết hàm ***search(x)*** để tìm trên b[] có phần tử nào bằng x không?

| Pascal | C++ |
|---|---|
| <pre>function search(x:longint):boolean;<br>   l:=1;r:=n;<br>   while l<=r do<br>     m:=(l+r) div 2;<br>     if b[m]=x then exit(true);<br>     if b[m] < x then l=m+1<br>     else r=m-1;<br>   exit(false);</pre> | <pre>bool search(int x)<br>   l=1;r=n;<br>   while(l<=r)<br>     m=(l+r)/2;<br>     if(b[m]==x) return true;<br>     if(b[m]<x) l=m+1;<br>     else r=m-1;<br>   return false;</pre> |

**code c mẫu, ko đệ qui**

```cpp
#include <bits/stdc++.h>
using namespace std;
int m,n,d=0;
int a[100001],b[100001];

bool bs(int x){
    int m;
    int l=1,r=n;
    while(l<=r){
        m=(l+r)/2;
        if(b[m]==x) return true;
        if(b[m]<x){
            l=m+1;
        }
        else r=m-1;
    }
    return false;
}

void nhap()
{
    cin>>m>>n;
    for(int i=1;i<=m;i++)
        cin>>a[i];
    for(int i=1;i<=n;i++)
        cin>>b[i];
}
int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    freopen("xuathien.inp","r",stdin);
    freopen("xuathien.out","w",stdout);
    nhap();
    sort(b+1,b+1+n);
    for(int i=1;i<=m;i++)
    {
        if(bs(a[i])==true) d++;
    }
    cout<<d;
}
```

**Giải 2, dùng lệnh lower_bound, upper_bound**

lower_bound(a+1,a+n, x) - a → chỉ số của phần tử nhỏ nhất ≥ x

upper_bound(a+1,a+n, x) – a → chỉ số của phần tử nhỏ nhất > x

**code c mẫu,**

```cpp
#include <bits/stdc++.h>
using namespace std;
int m,n,d=0;
int a[100001],b[100001];

void nhap(){
    cin>>m>>n;
    for(int i=1;i<=m;i++)
        cin>>a[i];
    for(int i=1;i<=n;i++)
        cin>>b[i];
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    freopen("xuathien.inp","r",stdin);
    freopen("xuathien.out","w",stdout);
    nhap();
    sort(b+1,b+1+n);
    for(int i=1;i<=m;i++){
          j=lower_bound(b+1,b+n,a[i]) - b;
          if(b[j]==a[i]) d++;
    }
    cout<<d;
}
```

> *Ghi chú khi chép lại:* bản gốc chưa khai báo biến `j` (cần `int j = ...`); ngoài ra nên dùng `b+1+n` để tìm trên cả mảng.
