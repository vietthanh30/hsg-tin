# V. ĐOẠN CON

> Bản gốc: [thuat_toan_NQV.pdf – trang 33](../thuat_toan_NQV.pdf#page=36)

## 1. Trượt cửa sổ

### Bài 23. DAYCON1034 – Dãy con

Xét dãy **a** gồm **n** số nguyên **a₁, a₂, …, aₙ** và một số nguyên dương **k.**

**Yêu cầu**: Tìm một đoạn gồm **k** phần tử liên tiếp trong dãy **a** có tổng lớn nhất.

**Input**
- Dòng đầu tiên của dữ liệu vào chứa hai số nguyên **n** và **k ( 1≤ n ≤ 10⁵, 1 ≤ k ≤ 10⁴)**
- Dòng thứ hai chứa **n** số nguyên của dãy **a**, mỗi phần tử có giá trị tuyệt đối không vượt quá **10⁹.**

**Output**: tổng của đoạn tìm được.

**Giới hạn:**
- 75% test có **k ≤ n ≤ 10³.**
- 25% test **có k ≤ n ≤ 10⁵.**

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 10 3<br>2 -5 4 7 -8 3 6 -4 8 -1 | 10 | Đoạn gồm 3 số có tổng lớn nhât là 6 -4 8 với tổng bằng 10. |

**giải c++**

Tính tổng tất các cả đoạn con có độ dài k, rồi tìm đoạn con có tổng lớn nhất.

gọi s[i] = a[i] + a[i+1] + … + a[i+k-1]

output = max(s[1], s[2], …, s[n – k + 1]

<u>**sub 1**</u>

Lặp i từ 1 đến n – k + 1

&nbsp;&nbsp;&nbsp;&nbsp;Lặp j từ i đến i+k-1 để tính tổng s[i]

Tìm max(s[1], s[2], …, s[n – k + 1]

<u>**sub 2**</u>

Tính s[1]

```
s[1]=   a[1] + a[2] +…+ a[k]
s[2]=          a[2] + …+ a[k] + a[k+1]  = s[1] – a[1] + a[k+1];
…
s[i] =                                  = s[i-1] - a[i-1] + a[i +( k – 1)].
```

Từ s[2] đến s[n-k+1] tính như sau:

&nbsp;&nbsp;&nbsp;&nbsp;s[i] = s[i-1]-a[i-1]+a[i+ k - 1].

(tổng sau = tổng trước bớt 1 phần tử đầu và thêm 1 phần tử cuối)

```
a[]   2    -5    4    7    -8    3    6    -4    8    -1
     s(i-1)-------------------------
           s(i)-------------------------
```

output = max(s[1], s[2], …, s[n-k+1])

**code c++**

https://ideone.com/SRjJQu

```cpp
#include <bits/stdc++.h>
using namespace std;

int n, a[100005],k;
long long s[1000005], maxx;
void nhap()
{
    cin>>n>>k;
    for(int i=1;i<=n;i++)
          cin>>a[i];
}
void giai()
{
     //tinh s[1]
     for(int i=1;i<=k;i++)
          s[1]=s[1]+a[i];
     //tinh s[2], s[3], ..., s[n]
     for(int i=2;i<=n-(k-1);i++)
          s[i]=s[i-1]-a[i-1]+a[i+(k-1)];
     //tim maxx
     maxx=s[1];
     for(int i=2;i<=n-(k-1);i++)
          if(s[i]>maxx) maxx=s[i];
     cout<<maxx;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    freopen("DAYCON1034.inp","r",stdin);
    freopen("DAYCON1034.out","w",stdout);
    nhap();
    giai();
}
```

## 2. Dãy vòng tròn

### Bài 24. DAYVONG – Dãy vòng tròn

Xét dãy **a** gồm **n** số nguyên **a₁, a₂, …, aₙ xếp theo hình vòng tròn** và một số nguyên dương **k.**

**Yêu cầu**: Tìm một đoạn gồm **k** phần tử liên tiếp trong dãy **a** có tổng lớn nhất.

**Input**
- Dòng đầu tiên của dữ liệu vào chứa hai số nguyên **n** và **k ( 1≤ n ≤ 10⁵, 1 ≤ k ≤ 10⁴)**
- Dòng thứ hai chứa **n** số nguyên của dãy **a**, mỗi phần tử có giá trị tuyệt đối không vượt quá **10⁹.**

**Output**: tổng của đoạn tìm được.

**Giới hạn:**
- 75% test có **k ≤ n ≤ 10³.**
- 25% test **có k ≤ n ≤ 10⁵.**

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 10 3<br>2 -5 4 7 -8 3 6 -4 8 -1 | 10 | Đoạn gồm 3 số có tổng lớn nhât là 6 -4 8 với tổng bằng 10. |

**giải**

Gấp đôi mảng a[] thành một mảng 2\*n phần tử.

Khi đó việc duyệt các đoạn con trên vòng tròn trở thành duyệt các đoạn con trên dãy nằm ngang a.

```
        2     -5
 -1                4
  8                7
 -4               -8
        6      3
```

a[] 2 -5 4 7 -8 3 6 -4 **8 -1 2** -5 4 7 -8 3 6 -4 8 -1

**code c++**

```cpp
#include <bits/stdc++.h>
using namespace std;

int n, a[200005],k;
long long s[1000005], maxx;
void nhap()
{
    cin>>n>>k;
    for(int i=1;i<=n;i++)
          cin>>a[i];
    for(int i=1;i<=n;i++) a[n+i]=a[i];
}
void giai()
{
     //tinh s[1]
     for(int i=1;i<=k;i++)
          s[1]=s[1]+a[i];
     //tinh s[2], s[3], ..., s[n]
     for(int i=2;i<=n;i++)
          s[i]=s[i-1]-a[i-1]+a[i+(k-1)];
     //tim maxx
     maxx=s[1];
     for(int i=2;i<=n;i++)
          if(s[i]>maxx) maxx=s[i];
     cout<<maxx;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    nhap();
    giai();
}
```

## 3. Dãy tiền tố, hậu tố

### Bài 25. TH – Tiền tố, hậu tố

Cho dãy gồm **N** số nguyên **a₁, a₂, …, a_N (N ≤ 10⁵; |aᵢ| ≤ 10⁹).**

**Yêu cầu**: thực hiện **Q (Q ≤ 10⁵)** truy vấn, mỗi truy vấn thuộc 1 trong 2 loại sau:
- **T x**: tính tổng các phần tử đầu dãy đến phần tử thứ **x**, tức là **a₁ + a₂ + … + aₓ**.
- **H x**: tính tổng các phần tử từ thứ **x** cho đến cuối dãy số, tức là **aₓ + aₓ₊₁ + … + a_N.**

**Input:**
- Dòng đầu ghi hai số nguyên dương **N** và **Q (1 ≤ N, Q ≤ 10⁵)**
- Dòng thứ hai ghi **N** số nguyên **a₁, a₂, …, a_N (aᵢ ≤ 10⁹)**
- **Q** dòng sau, mỗi dòng ghi một kí tự (**T** hoặc **H**) và một số nguyên **x** mô tả một truy vấn **(1 ≤ x ≤ N)**

**Output:** mỗi dòng ghi câu trả lời cho một truy vấn.

**Giới hạn:**
- 75% test có **N, Q ≤ 10³**
- 25% test không ràng buộc.

**Ví dụ:**

| Input | Output |
|---|---|
| 7 3<br>5 -2 1 6 -3 4 5<br>T 3<br>H 6<br>H 2 | 4<br>9<br>11 |

**giải**

https://youtu.be/0wBsZCBh31w

**sub 1**

đọc từng truy vấn

&nbsp;&nbsp;&nbsp;&nbsp;lặp qua các phần tử trong đoạn con tương ứng với truy vấn

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;để tính tổng

```cpp
char x;
int x;
for(int i=1;i <= q; i++){
     cin>>c>>x;
     s = 0;
     if(c == 'T'){
          for(int j=1;j <=x;j++) s = s + a[j];
     }
     else{
          for(int j=x;j <=n;j++) s = s + a[j];
     }
     cout<<s<<endl;
}
```

**sub 2**

tạo và tính 2 mảng trước:

f[i] là tổng các phần tử từ a[1] đến a[i]

f[i] &nbsp;&nbsp;= <u>**a[1] + a[2] + … + a[i-1]**</u> + a[i]

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;= **f[i – 1]** + a[i]

g[i] là tổng các phần tử từ a[i] đến a[n]

g[i] &nbsp;&nbsp;= a[i] + <u>**a[i+1] + … + a[n]**</u>

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;= a[i] + **g[i + 1]**

đề bài có thể thay đổi thành đếm, tìm max, min, …

f[i] = max(<u>**a[1], a[2], …, a[i-1]**</u>, a[i]) = max(f[i-1], a[i])

```cpp
long long f[100005];


f[0] = 0;
for(int i=1; i <= n;i++) f[i] = f[i-1] + a[i];
g[n+1] = 0;
for(int i=n; i >= 1; i--) g[i] = a[i] + g[i+1];

for(int i=1;i <= q; i++){
     cin>>c>>x;
     s = 0;
     if(c == 'T'){
          s = f[x];
     }
     else{
          s = g[x];
     }
     cout<<s<<endl;
}
```

**Code c++**

```cpp
#include <bits/stdc++.h>
using namespace std;

long long a[100005],f[100005],g[100005],n,q,s,x;
char c;

int main(){
    cin>>n>>q;
    for(int i=1;i<=n;i++) cin>>a[i];
    f[0] = 0;
    for(int i=1; i <= n;i++) f[i] = f[i-1] + a[i];
    g[n+1] = 0;
    for(int i=n; i >= 1; i--) g[i] = a[i] + g[i+1];
    for(int i=1;i <= q; i++){
        cin>>c>>x;
        s = 0;
        if(c == 'T')
            s = f[x];
        else
            s = g[x];
        cout<<s<<endl;
    }
}
```

## 4. Tính tổng, đếm phần tử trong đoạn con

### Bài 26. DOANLT – Đoạn con liên tiếp

Cho số nguyên dương **N** và dãy **A** gồm **N** số nguyên. Bạn được cho **M** truy vấn, mỗi truy vấn cung cấp 2 số **x, y.**

**Yêu cầu:** với mỗi truy vấn bạn phải tính tổng đoạn con liên tiếp từ **a[x]** đến **a[y]**

**Input**
- Dòng đầu là số nguyên **N (0 < N ≤ 10⁶)**
- Dòng sau gồm **N** số nguyên **a₁, a₂, ..., a_N. (|aᵢ|<1000)**
- Dòng tiếp theo là số nguyên dương **M (0 < M ≤ 10⁶)**
- **M** dòng tiếp theo, mỗi dòng ghi 2 số **x, y (1 ≤ x ≤ y ≤ N)**

**Output**: Xuất **M** dòng, dòng thứ **i** là kết quả của truy vấn thứ **i.**

**Giới hạn:**
- 75% số test có **N, M ≤ 1000**
- 25% không có ràng buộc.

**Ví dụ:**

| Input | Output |
|---|---|
| 6<br>-1 <u>8 -3 -1 8</u> -7<br>2<br>2 5<br>4 6 | 12<br>0 |

**Giải,**

https://youtu.be/ms5zpZlM0Dw

**Cách đơn giản**

Với mỗi truy vấn x, y, dùng vòng for để tính tổng

```cpp
cin>>m;
for(int i=1; i <= m; i++){
     cin>>x>>y;
     s = 0;
     for(int j=x; j <= y;j++) s = s + a[j];
     cout<<s<<end;
}
```

**Cách tối tưu**

Đầu tiên ta xây dựng mảng f với:

```
f[i] = a[1] + a[2] + … + a[i-1] + a[i]
     = (a[1] + a[2] + … + a[i-1]) + a[i]
     = f[i - 1] + a[i]
```

Sau khi có mảng f[], công thức tính tổng s từ a[x] đến a[y] như sau:

**s = a[x] + a[x+1] + … + a[y] = f[y] - f[x - 1]**

**Chứng minh:**

```
    f[y]     =  a[1] + a[2] + … + a[x - 1] + a[x] + a[x+1] + …. + a[y]
  - f[x - 1] =  a[1] + a[2] + … + a[x - 1]
---------------------------------------------------------------------
    s        =  0 +    0   +       0       + a[x] + a[x + 1] + … + a[y]
```

**code c mẫu**

```cpp
#include <bits/stdc++.h>
using namespace std;
int n,m,x,y;
long long s;
int a[1000009], f[1000009];

void doc (){
    cin>>
    for (int i=1;i<=n;i++) cin>>a[i];
}

void tinh_f(){
     f[0]=0;
     for (int i=1;i<=n;i++) f[i] = f[i-1] + a[i];
}

void xuly(){
     cin>>m;
     for (int i=1;i<=m;i++){
        cin>>x>>y ;
        s = f[y] - f[x-1];
        cout<<s<<endl;
     }
}

int main(){
     freopen("DOANLT.inp", "r", stdin);
     freopen("DOANLT.out", "w", stdout);
     doc();
     tinh_f();
     xuly();

}
```

> *Ghi chú khi chép lại:* trong hàm `doc()` bản gốc ghi `cin>>` thiếu biến; ý đúng là `cin>>n;`.

## 5. Tăng đoạn con

### Bài 27. TANGDOAN – Tăng đoạn

Cho dãy **n** số nguyên **a[1], a[2], …, a[n].** Ta thực hiện **p** truy vấn loại **1**, mỗi truy vấn có dạng **x y** sẽ tăng các phần tử trong đoạn **a[x], a[x+1], …, a[y]** lên **1** đơn vị. Sau đó ta thực hiện tiếp **q** truy vấn loại **2**, mỗi truy vấn có dạng **x y** sẽ cho biết tổng các số trong đoạn **a[x], a[x+1], …, a[y]**

**Input**
- Dòng đầu ghi số nguyên dương **n (1 ≤ n ≤ 10⁵)**
- Dòng thứ hai ghi **n** số nguyên **a[1], a[2], …, a[n] (|a[i]| ≤ 10⁶)**
- Dòng thứ ba ghi số nguyên dương **p (1 ≤ p ≤ 10⁵)**
- **p** dòng tiếp theo, mỗi dòng ghi 2 số **x y** là thông tin 1 truy vấn loại **1 (1 ≤ x ≤ y ≤ n)**
- Dòng tiếp theo ghi số nguyên dương **q (1 ≤ q ≤ 10⁵)**
- **q** dòng tiếp theo, mỗi dòng ghi 2 số **x y** là thông tin 1 truy vấn loại **2. (1 ≤ x ≤ y ≤ n)**

**Output:** Ghi **q** dòng, mỗi dòng là kết quả 1 truy vấn loại **2** theo thứ tự.

**Giới hạn:**
- 75% test có **n, p, q ≤ 10³.**
- 25% test không có giới hạn gì thêm

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 5<br>3 -2 1 4 2<br>2<br>1 5<br>2 4<br>2<br>2 5<br>3 4 | 12<br>9 | Sau truy vấn loại 1 (1,5), dãy là:<br>4 -1 2 5 3<br>Sau truy vấn loại 1 (2,4), dãy là:<br>4 0 3 6 3<br>Kết quả truy vấn loại 2 (2,5) là<br>4 + 0 + 3 + 6 + 3 = 12<br>Kết quả truy vấn loại 2 (3,4) là<br>3 + 6 = 9 |

**Giải , tăng đoạn**

https://youtu.be/rOzrpPNmjqw

**cách đơn giản:**

với mỗi truy vấn loại 1

&nbsp;&nbsp;&nbsp;&nbsp;duyệt từ a[x] đến a[y]

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;tăng các phần tử lên 1

**cách tối ưu:**

Gọi b[i] = lượng tăng của giá trị a[i] tính từ truy vấn đầu tiên đến truy vấn hiện tại

```
a[]               3    -2    1    4    2
b[]   ban đầu     0     0    0    0    0
      (1,5)       1     1    1    1    1
      (2, 4)      1     2    2    2    1
                  4     0    3    6    3
```

Tinh mảng b[] sau p truy vấn loại 1 rồi cập nhật mảng a[].

Cách làm:

Với truy vấn (x, y) ta tăng **b[x]** lên 1 và giảm **b[y+1]** xuống 1.

sau p truy vấn, cập nhật lại **b[i] = b[i-1]+b[i]**

```
b[]   ban đầu        0    0    0    0    0    0
      (1,5)     0    1    0    0    0    0   -1   →  0 1 1 1 1 1 0
(2, 4)          0    1    1    0    0   -1   -1   →  0 1 2 2 2 1 0
```

**cài đặt**

```cpp
    cin>>p;
    for(ll i=1;i<=p;i++)
    {
        cin>>x>>y;
        b[x]++;b[y+1]--;
    }
    for(int i=1;i<=n;i++) b[i]=b[i]+b[i-1];
    for(int i=1;i<=n;i++) a[i]=a[i]+b[i];
```

Với truy vấn loại 2 ta dùng kỹ thuật tính tổng đoạn con.

Xem bài DOANLT ở level 5 tại https://youtu.be/eUmIIR6KPSM

**code c++**

```cpp
#include<bits/stdc++.h>
using namespace std;
#define ll long long
ll n,a[100005],b[100005],f[100005],p,q,x,y;
void nhap(){
    cin>>n;
    for(ll i=1;i<=n;i++) cin>>a[i];
}

void giai(){
    cin>>p;
    for(ll i=1;i<=p;i++){
        cin>>x>>y;
        b[x]++;b[y+1]--;
    }
    for(int i=1;i<=n;i++) b[i]=b[i]+b[i-1];
    for(int i=1;i<=n;i++) a[i]=a[i]+b[i];
    f[0]=0;
    for(ll i=1;i<=n;i++) f[i]=f[i-1]+a[i];
    cin>>q;
    for(ll i=1;i<=q;i++){
        cin>>x>>y;
        cout<<f[y]-f[x-1]<<endl;
    }
}

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    freopen("tangdoan.inp","r",stdin);
    freopen("tangdoan.out","w",stdout);
    nhap();
    giai();
}
```
