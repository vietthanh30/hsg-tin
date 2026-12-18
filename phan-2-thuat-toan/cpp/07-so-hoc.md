# VII. SỐ HỌC

> Bản gốc: [thuat_toan_NQV.pdf – trang 50](../thuat_toan_NQV.pdf#page=53)

## 1. Kiểm tra số chính phương

### Bài 31. CPHUONG – Kiểm tra số chính phương (k1.4)

**Số chính phương** là bình phương của một số nguyên. Ví dụ: 9 = 3² nên là số chính phương. 10 không phải số chính phương.

**Yêu cầu**: Cho số tự nhiên n. Cho biết n có phải số chính phương hay không?

**Input**: ghi số tự nhiên **n (n ≤ 10¹⁸)**

**Output**: kết luận theo yêu cầu đề bài.

**Ví dụ:**

| Input | Output |
|---|---|
| 9 | 9 la so chinh phuong |
| 10 | 10 khong la so chinh phuong |

- 50% test có **n ≤ 10⁹.**
- 50% test có **n ≤ 10¹⁸**

**Giải TRUNC**

**sub 1**

```cpp
bool ktcp(long long x){
     i = 1;
     while(i*i < x) i++;
     if(i*i == x) return true;
     else return false;
}
```

**sub 2**

n là số chính phương khi sqrt(n) là số nguyên.

sqrt(9) = 3

sqrt(10) = 3.1622776601

Dùng hàm làm tròn xuống để kiểm tra một số x có là số nguyên hay không?

**Code c++**

```cpp
#include <bits/stdc++.h>
using namespace std;

long long n,x;

int main(){
    cin>>n;
    x = int(sqrt(n));
    if(x*x==n)
       cout<<n<<" la so chinh phuong";
    else
       cout<<n<<" khong la so chinh phuong";
}
```

## 2. Đếm số lượng số chinh phương ≤ n

### Bài 32. DSCP – Đếm số chính phương

Cho số **N ≤ 10¹⁸**. Cho biết có bao nhiêu số chính phương **≤ N.**

**Input**: ghi số nguyên dương **N (N ≤ 10¹⁸)**

**Output**: ghi số lượng số chính phương **≤ N.**

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 20 | 4 | 1, 4, 9, 16 |

**Giới hạn:**
- 50% test có **N ≤ 10⁸**
- 50% test không có ràng buộc gì thêm

**Cách đơn giản**

Lặp i từ 1 đến n

&nbsp;&nbsp;&nbsp;&nbsp;Kiểm tra i có là số chính phương

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Nếu có thì tăng biến đếm.

**Cách tối ưu**

Số lượng số chính phương ≤ n là int(sqrt(n))

int(sqrt(20)) = 4

**code c++**

```cpp
#include <bits/stdc++.h>
using namespace std;

long long n,x;

int main(){
    cin>>n;
    x = int(sqrt(n));
    cout<<x;
}
```

## 3. Cộng, nhân mod

- **(A + B) % C = ((A % C) + (B % C)) % C**
- **(A \* B) % C = ((A % C) \* (B % C)) % C**
- **A / B mod m = (A \* B^(m – 2)) mod m** (chỉ áp dụng khi gcd(B, m) = 1)
- (A/B) mod C = (A mod (BC)/B) mod C

### Bài 33. KCHUSO – Tìm k chữ số cuối cùng

Cho ba số nguyên dương **M, N , K**. Tìm **K** chữ số cuối cùng của **Mᴺ.**

**Input**: ba số nguyên dương **M, N , K. (0 < K ≤ 9, 0 ≤ M, N ≤ 10⁶)**

**Output**: **K** chữ số cuối của **Mᴺ.**

**Giới hạn:**
- 50% test có **M, N ≤ 10**
- 50% test không có ràng buộc gì thêm.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 2 10 2 | 24 | 2¹⁰ = 1024, hai chữ số cuối là 24. |

**Video**

video k chuso c https://youtu.be/TavQvYc_U-g

**Giải, sub1**

K chữ số cuối cùng của một số A là A %10ᵏ. Nên output bài toán là Mᴺ % 10ᵏ.

ví dụ: lấy 3 chữ số cuối của M = 2, N = 10. ta lấy 2¹⁰ % 10³ hay 1024 % 1000 được 024

tính Mᴺ, sau đó % 10ᴷ.

**giải, sub 2**

Áp dụng tính chất **(A \* B) % C = ((A % C) \* (B % C)) % C**

ví dụ: A = 10¹², B = 10¹⁵, C = 10³

cs = 10ᵏ

res = Mᴺ % cs = (Mᴺ⁻¹\*M) % cs = (Mᴺ⁻¹ % cs)\*(M % cs)) % cs;

```cpp
     cs=1;
     for(int i=1; i<=k; i++) cs=cs*10;
     res=1;
     for(int i=1; i<=n; i++)
          res=((res)*(M % cs)) % cs;
```

Chú ý trường hợp:

M = 2; N = 10; K = 3. tìm 3 chữ số cuối của 2¹⁰.

output là 024.

nhưng res cho ra là 24 vì 1024 mod 1000 = 24

Nếu kết quả res chưa đủ k chữ số ta thêm '0' vào trước.

**Code c mẫu**

```cpp
#include<bits/stdc++.h>
using namespace std;
int d;

int lt(int n){
    int s=1;
    for(int i=1; i<=n; i++)
        s*=10;
    return s;
}

int scs(long long s){
    int d=0;
    if(s==0) return 1;
    while(S>0){
        d++;
        s/=10;
    }
    return d;
}

int main(){
    int m,n,k;
    cin>>m>>n>>k;
    d=lt(k);
    long long s=1;
    for(int i=1; i<=n; i++)
        s = (s*(m%d))%d;
    if(scs(s)<k)
        for(int i=0; i<k-scs(s); i++) cout<<"0";
    cout<<s;
}
```

> *Ghi chú khi chép lại:* trong hàm `scs` bản gốc viết `while(S>0)` (chữ S hoa), ý đúng là `while(s>0)`.

## 4. Tìm ước của số tự nhiên n

### Bài 34. TIMUOC – Đếm ước

cho số nguyên dương **n (n ≤ 10¹²). đếm số lượng ước số nguyên dương của n.**

**Ví dụ:**

| input | output | giải thích |
|---|---|---|
| 30 | 8 | <u>1 2 3 5</u> 6 10 15 30 |
| 36 | 9 | 1 2 3 4 6 9 12 18 36 |

**giới hạn:**
- 75% số test có **n ≤ 10⁶**
- 25% số test không có ràng buộc gì thêm

**giải**

timuoc c https://youtu.be/YV1U3zL6UoM

**sub1**

```cpp
d = 0;
for(int i=1; i <= n; i++){
     if(n % i == 0) d++;
cout<<d;
```

**sub2**

xét các ước của 30

```
1    2    3    5    |    6    10    15    30
```

nếu i là ước của n thì n / i cũng là ước.

xét các ước của **36**

```
1    2    3    4    |6    9    12    18    36
```

nếu i là ước của n thì n / i cũng là ước.

```cpp
d = 0;
for(int i = 1; i <= int(sqrt(n)); i++)
     if(n % i == 0) d = d + 2;
if(sqrt(n)  == int(sqrt(n)) d = d - 1;
```

*\* các số nguyên đều có số lượng ước số là chẵn, chỉ riêng số chính phương có số lượng ước là lẻ.*

**code c++**

```cpp
#include <bits/stdc++.h>
using namespace std;

long long n,d;
int main(){
    cin>>n;
    for(int i=2;i<=int(sqrt(n));i++)
        if(n%i==0) d=d+2;
    if(sqrt(n)==int(sqrt(n)))
    d--;
    cout<<d;
}
```

> *Ghi chú khi chép lại:* vòng lặp bản gốc bắt đầu từ `i=2` nên bỏ sót cặp ước (1, n): ví dụ n = 30 cho ra 6 (đúng là 8). Cần cho `i` chạy từ 1 như đoạn giả mã sub2 ở trên.

## 5. ucln & bcnn

### Bài 35. UCLN – Tìm ước chung lớn nhất

Tìm UCLN của 2 số nguyên dương **m** và **n**.

**Input**: 2 số **m** và **n (0 <= m, n <= 10¹⁸)**

**Output**:
- Dòng đầu là ước chung lớn nhất

**Ràng buộc:**
- 50% test có m, n ≤ 10⁹
- 50% test có m, n ≤ 10¹⁸

**Ví dụ:**

| Input | Output |
|---|---|
| 12 8 | 4 |

**giải**

https://youtu.be/TavQvYc_U-g

**sub 1**

lần lượt tìm các ước của m, n lưu vào mảng mm, nn

```
mm    1    2    3    4    6    12
nn    1    2    4    8
```

duyệt 2 mảng ngược từ lớn về bé, để tìm phần tử đầu tiên bằng nhau

**sub 2**

Dùng thuật toán Euclid để tìm ƯCLN
- ucln(a, b) = ucln(b, a % b)
- ucln(a, 0) = a

```cpp
long long gcd(long long a, long long b) {
    long long tmp;
    while(b != 0) {
        tmp = a % b;
        a = b;
        b = tmp;
    }
    return a;
}
```

dùng hàm **__gcd(x, y)** trong c++ để tìm ucln của 2 số x, y.

**code c++**

```cpp
cin>>m>>n;
k = __gcd(m,n);
cout<<k;
```

### Bài 36. BCNN – Tìm bội chung nhỏ nhất

Tìm BCNN của 2 số nguyên dương m và n.

**Input**: 2 số m và n (0 <= m, n <= 10⁹)

**Output**: bội chung nhỏ nhất.

**Ví dụ:**

| Input | Output |
|---|---|
| 12 8 | 24 |

**giải**

**cách 1**

NX: m \* n chắc chắn là 1 bội chung của m và n. nên bcnn ≤ m \* n.

tìm các bội của số m và ≤ m \* n lưu vào mảng mm

tìm các bội của số n và ≤ m \* n lưu vào mảng nn

tìm phần tử chung bằng nhau, nhỏ nhất.

**cách 2**

lcm(a, b) = (a \* b) / gcd(a, b) = (a / gcd(a, b)) \* b

**code c++**

```cpp
cin>>m>>n;
lcm = (m / __gcd(m, n)) * n;
cout<<lcm;
```

## 6. Kiểm tra nguyên tố

### Bài 37. KTNT – Kiểm tra nguyên tố

Số nguyên tố là số chỉ có 2 ước là 1 và chính nó. Ví dụ: 5, 19, 31, … là các số nguyên tố. 15, 24, không là số nguyên tố.

Cho số nguyên dương **n (n ≤ 10¹²).** cho biết **N** có là số nguyên tố không?

**Giới hạn**
- 50% test có **n ≤ 10⁶.**
- 50% test có **n ≤ 10¹².**

**Ví dụ:**

| Input | Output |
|---|---|
| 30 | khong |
| 31 | co |

**giải**

https://youtu.be/sLxIXWjqOQ0

số nguyên tố là số chỉ có đúng 2 ước là 1 và chính nó hay là số <u>không có ước nào lớn hơn 1 và nhỏ hơn nó.</u>

**sub1:**

duyệt i từ 2 đến n – 1 xem n có chia hết cho số i nào không?

**sub2:**

duyệt i từ 2 đến sqrt(n)

**code**

```cpp
bool ktnt(long long x){
     if(x < 2) return false;
     for(int i = 2; i <= int(sqrt(x));i++)
          if(x % i == 0) return false;
     return true;
}
```

**code cải tiến**

```cpp
bool ktnt(long long a) { // Kiểm tra số nguyên tố
     if (a < 2) return false;
     if (a == 2 || a == 3) return true;
     if (a % 2 == 0 || a % 3 == 0) return false;
     for (int j = 5; j <= sqrt(a); j += 6) {
          if (a % j == 0 || a % (j + 2) == 0) return 0;
     }
     return 1;
}
```

## 7. Sàng nguyên tố

### Bài 38. PNUMBER – Tìm số nguyên tố

Hãy tìm tất cả các số nguyên tố trong đoạn **[A, B]** .

**Input:** Gồm 2 số nguyên **A** và **B** cách nhau bởi 1 dấu cách **(1 ≤ A ≤ B ≤ 2.10⁶) .**

**Output:** Ghi ra tất cả các số nguyên tố trong đoạn **[A, B].** Mỗi số trên 1 dòng .

**Giới hạn:**
- I. 75% test có 1 <= A <= B <= 10⁵.
- II. 25% test không có ràng buộc gì thêm

**Ví dụ**

| Input | Output |
|---|---|
| 1 10 | 2<br>3<br>5<br>7 |

**Giải – SÀNG**

https://youtu.be/xz4pemSALZo

**sub 1**

viết hàm ktnt(x) để kiểm tra các số từ A -> B.

```cpp
for(int i = A; i <= B; i++){
     if(ktnt(i) == true) cout<<i<<endl;
}
```

**sub 2**

Thuật toán "Sàng nguyên tố" dùng để kiểm tra tính nguyên tố của các số trong phạm vi từ 1 đến max (khoảng 10⁷).

Sau khi chạy thuật toán, ta được mảng **p[]** với

**p[i]** &nbsp;&nbsp;= **0** nếu **i** là nguyên tố,

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;= 1 nếu không phải nguyên tố.

```
p[]   1    0    0    1    0    1    0    1    1    1     0     1    …
      1    2    3    4    5    6    7    8    9    10    11    12   …
```

Ý tưởng thuật toán sàng nguyên tố: với mỗi số nguyên tố i, ta duyệt qua các bội j của i và đánh dấu không phải nguyên tố.

```cpp
void sang(int maxx);
   //khoi tao p[]={0}
   p[1]=1;
   for(int i=2;i<=int(sqrt(maxx));i++)  //i  = 2, 3, 4
     if(p[i]==0){
        j=i*i;       // j  = 2*5, 3*5, 4*5, 5*5, ...max
        while(j<=maxx)
          p[j]=1;
          j=j+i;
```

Thực hiện sàng nguyên tố tới b, lặp i từ a → b và dùng mảng p[] để kiểm tra i có là nguyên tố không?

**code c++ mau**

```cpp
#include <bits/stdc++.h>
using namespace std;
#define maxx 2000005

int a, b;
int p[maxx+1];

void sang(int maxx){
    p[0] = 1;
    p[1] = 1;
    for (int i=2;i<=int(sqrt(maxx));i++){
        if (p[i] == 0){
          j=i*i;
          while(j<maxx){
              p[j]=1;
              j=j+i;
          }
        }
    }
}

void xuat(){
    for (int i=a;i<=b;i++){
        if (p[i] == 0)
            cout<<i<<endl;
    }
}

int main(){
    //freopen("PNUMBER.inp", "r", stdin);
    //freopen("PNUMBER.out", "w", stdout);
    cin>>a>>B;
    sang(2000000);
    xuat();
}
```

## 8. Sàng – tìm số lượng ước ()

### Bài 39. TONGSLUOC – Tổng số lượng ước

Cho dãy **N** số nguyên **a₁, a₂, …, a_N**. Gọi **d(i)** là số lượng ước của số nguyên **i**.

Hãy tính tổng **S = d(a₁) + d(a₂) + … + d(a_N).**

**Input**

Dòng 1 là số nguyên dương N (N ≤ 10⁶)

Dòng 2 là N số a1, a2, …, aN (1 ≤ aᵢ ≤ 10⁶)

Output: tổng S.

**Giới hạn:**

50% test có **N ≤ 10³.**

50% test có N ≤ 10⁶.

Ví dụ:

| Input | Output | Giải thích |
|---|---|---|
| 3<br>2 6 24 | 14 | d(2) = 2<br>d(6) = 4<br>d(24) = 8<br>S = 14 |

**giải, sub1**

Dùng thuật toán đếm số lượng ước.

**giải, sub2**

Cải tiến thuật toán sàng nguyên tố để tính mảng d

với d[i] = số lượng ước của số i.

**code**

```cpp
void sang(int maxx){
    for(int i = 1; i * i <= maxx; i++){
        d[i * i]++;
        for(int j = i * i + i; j <= n; j += i) d[j] += 2;
    }
}

void giai(){
     sang(1e6);
     for(int i=1;i<=n;i++){
          s=s+d[a[i]];
     }
}
```

> *Ghi chú khi chép lại:* vòng trong phải là `j <= maxx` (bản gốc ghi `j <= n` — số phần tử của dãy — nên với ví dụ của đề cho ra 2 thay vì 14).

## 9. Sàng trên đoạn ()

### Nhà toán học

Một nhà toán học đang làm việc với các số nguyên tố cần sự giúp đỡ của bạn. Cụ thể, nhà toán học có **T** câu hỏi, mỗi câu hỏi là một cặp số **L** và **R**, bạn cần trả lời số lượng số nguyên tố nằm trong đoạn **[L, R]**, tính cả hai đầu. Nhận thấy các coder của lớp **chuyentin.pro** có khả năng trả lời được câu hỏi này, nhà Toán học nhờ các bạn trợ giúp. Các bạn hãy giúp nhà Toán học nhé.

**Yêu cầu**: Hãy viết chương trình trả lời các truy vấn của nhà Toán học.

**Input**
- Dòng đầu chứa số nguyên dương **T (1 ≤ T ≤ 1000)** là số truy vấn.
- **T** dòng tiếp theo, mỗi dòng ghi hai số nguyên dương, dòng thứ **i + 1** ghi cặp số **Lᵢ, Rᵢ (1 ≤ Lᵢ ≤ Rᵢ ≤ 10⁹)** là các tham số của truy vấn thứ **i.**
- Tổng độ dài của các đoạn truy vấn không vượt quá **10⁶.**

**Output**: gồm **T** dòng, dòng thứ **i** chứa một số nguyên là câu trả lời của truy vấn thứ **i**

**Ràng buộc**: 50% số điểm của bài tương ứng với các test có **Lᵢ, Rᵢ ≤ 10⁵** và tổng độ dài các đoạn truy vấn không vượt quá **10⁵.**

**Ví dụ:**

| Input | Output |
|---|---|
| 2<br>1 50<br>10000000 10000050 | 15<br>1 |

**Tóm tắt**

*Tìm số lượng số nguyên tố nằm trong đoạn [L; R] (1 ≤ L ≤ R ≤ 10⁹)*

**giải, sàng trên đoạn, 2019 olp304 k10**

với mỗi đoạn sử dụng cách sàng nguyên tố trên đoạn số nguyên để đếm số số nguyên tố

link cách sàng nguyên tố trên đoạn: https://vnoi.info/wiki/translate/he/Number-Theory-2

dánh dấu các số nguyên tố trong đoạn [L; R]

p[i] = true nếu (i + L) là số nguyên tố.

L = 1e7; R = 1e7 + 50;

bool p[51];

p[0] lưu tính nguyên tố của số 1e7

khởi tạo tất cả là true

với mỗi số nguyên i, thì các bội của i trong đoạn [L; R] được gán false

**code c++ mẫu**

```cpp
#include <bits/stdc++.h>
using namespace std;
#define ll long long
int l,r,n;

int dem(int l,int r){
    bool p[r-l+1];
    memset(p,true,sizeof(p));
    for (int i=2;i<=sqrt(r);i++){  // j = 1e7 + 2, 1e7 + 5, ...
        for (int j=max(i*i,((l+i-1)/i)*i);j<=r;j+=i)
            p[j-l]=false;
    }
    if (l==1) p[0]=false;
    int dem=0;
    for (int i=0;i<=r-l;i++)
        if (p[i]) dem++;
    return dem;
}
int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin>>n;
    for (int i=0;i<n;i++){
        cin>>l>>r;
        cout<<dem(l,r)<<"\n";
    }
    return 0;
}
```

## 10. Phân tích thừa số nguyên tố

### Bài 40. TSNT – Phân tích thừa số nguyên tố

Cho số nguyên dương **N**. Hãy phân tích số **N** thành tích của các số thừa số nguyên tố.

**Input**: số nguyên dương **N (N ≤ 10¹⁴)**

**Output:** các thừa số nguyên tố theo thứ tự tăng dần.

**Ví dụ:**

| Input | Output |
|---|---|
| 100 | 2 2 5 5 |
| 101 | 101 |

**giải 1**

Làm theo cách phân tích thừa số nguyên tố được học ở lớp 6

vd: n = 600

```
n     |    i
-----------------
600   |    2
300   |    2
150   |    2
75    |    3
25    |    5
5     |    5
1     |
```

Ta tìm từng thừa số i của n bằng cách Lặp từ i:=2 đến sqrt(n), nếu n chia hết cho i, ta chia n cho i nhiều lần đến khi không còn chia hết và chuyển qua số i tiếp theo. Mỗi lần chia ta xuất i.

```cpp
void pt_thua_so(){
   i=2;
   while(i<=int(sqrt(n))){
     while(n%i==0){
        cout<<i<<" ";
        n=n/i;
     }
     i++;
   }
   if(n>1) cout<<n;
}
```

**code c++**

https://ideone.com/mfg0e5

```cpp
#include <bits/stdc++.h>
using namespace std;

long long n;

void pt_tsnt(){
    int i=2;
    while(i<=int(sqrt(n))){
          while (n % i == 0){
               n=n/i;
               cout<<i<<" ";
          }
          i++;
     }
     if(n>1) cout<<n;
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    //freopen("tsnt.inp","r",stdin);
    //freopen("tsnt.out","w",stdout);
    cin>>n;
    pt_tsnt();
}
```

**code pascal mẫu**

https://ideone.com/XCCDHA

```pascal
var n:int64;

procedure pt_thua_so;
var i:longint;
begin
        i:=2;
        while i<= trunc(sqrt(n)) do
        begin
                while n mod i=0 do
                begin
                        write(i,' ');
                        n:=n div i;
                end;
               inc(i);
        end;
        if n>1 then write(n);
end;

begin
     assign(input, 'tsnt.inp');reset(input);
     assign(output, 'tsnt.out');rewrite(output);
     read(n);
     pt_thua_so;
end.
```

## 11. Phân tích thừa số nguyên tố bằng sàng

### Bài 41. PTNS – Phân tích nhiều số

Cho dãy số **a₁, a₂, …, a_N (N ≤ 10⁵; aᵢ ≤ 5\*10⁶).** Hãy cho biết phần tử **aᵢ** nào khi phân tích thừa số nguyên tố thì có tổng số mũ của các thừa số lớn nhất.

**Input:**
- Dòng đầu ghi số nguyên dương **N (1 ≤ N ≤ 10⁶)**
- Dòng sau ghi **N** số nguyên dương **a₁, a₂, …, a_N (2 ≤ aᵢ ≤ 5\*10⁶)**

**Output**: ghi tổng số mũ lớn nhất tìm được.

**Giới hạn:**
- 50% số test có **n ≤ 10³.**
- 50% số test không có ràng buộc gì thêm.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 5<br>8 9 10 81 100 | 4 | 8 = 2³<br>9 = 3²<br>10 = 2¹ . 5¹<br>81 = 3⁴<br>100 = 2². 5² |

**giải**

cải tiến lại thuật toán sàng nguyên tố.

p[i] = ước số nguyên tố nhỏ nhất của i

vd: p[6] = 2, p[35] = 5

**code c++**

```cpp
#include <bits/stdc++.h>
using namespace std;

int n,a[1000005],p[1000005],ma,s;

void sang(int maxx){
     for(int i = 1; i <= maxx; i++) p[i] = i;
     for(int i = 2; i <= sqrt(maxx); i++)
          if(p[i] == i)
               for(int j = i * i; j <= maxx; j += i)
                    if(p[j] == j) p[j] = i;
}

int ptts(long long n){   //chi phan tich duoc cac so n <= 10^7
     int d=0;
     int i = p[n];
     while(n > 1){
          d++;
          n = n / i;
          i = p[n];
     }
     return d;
}
int main(){
    sang(1e6);
     cin>>n;
     for(int i=1;i<=n;i++) {
          cin>>a[i];
          s=ptts(a[i]);
          if(s>ma) ma=s;
     }
     cout<<ma;
}
```

> *Ghi chú khi chép lại:* đề cho aᵢ ≤ 5·10⁶ nhưng bản gốc chỉ sàng tới 10⁶ (mảng `p[1000005]`); cần khai báo mảng và gọi `sang(5000000)`.

## 12. Đếm số lượng ước

nếu số tự nhiên N khi phân tích thừa số nguyên tố có dạng:

N = p1^k1 \* p2^k2 \* … \* px^kx

thì số lượng ước của N là

SL = (k1 + 1) \* (k2 + 1) \* … \* (kx + 1)

vd: n = 600

```
n     |    i
-----------------
600   |    2
300   |    2
150   |    2
75    |    3
25    |    5
5     |    5
1     |
```

600 = 2³ \* 3¹ \* 5²

có số lượng ước là (3 + 1)\*(1+1)\*(2+1) = 24

## 13. Đếm số lượng thừa số x trong N! (k3.2)

### Bài 42. CHUSO0 – Đếm chữ số 0 tận cùng của N!

Cho số nguyên dương **N**. Hãy đếm số lượng chữ số **0** tận cùng của **N!.**

Ví dụ: **N = 10**, ta có **10! = 3628800**, có **2** chữ số **0** tận cùng.

**Input**: số nguyên dương **N (N ≤ 10⁵)**

**Output**: số lượng chữ số **0** tận cùng của **N!**

**Giới hạn:**
- 50% test có N ≤ 20.
- 50% test có N ≤ 10⁵.

**Ví dụ:**

| Input | Output |
|---|---|
| 10 | 2 |

**Thuật toán SOHOC**

**sub 1**

Tính N!, dùng phép %10, /10 để đếm số lượng chữ số 0 đứng cuối

**sub 2**

Trong dãy tích n!=1\*2\*3\*…\*n nếu có 1 thừa số 5 sẽ nhân với 1 thừa số 2 để tạo ra thừa số 10 (1 chữ số 0). Vì số lượng thừa số 2 nhiều hơn thừa số 5, nên ta chỉ cần đếm số thừa số 5 để biết tạo được bao nhiêu số 0.

Vd: 27! = 1.2.3.(2.2).**5**.(3.2).7.8.9.(2.**5**).11.12.13.14.(3.**5**).16.17.18.19.(4.**5**).21.22.23.24.(**5.5**).26.27 có 6 thừa số 5 nên 27! có 6 chữ số 0 ở cuối.

<u>**Cài đặt**</u>

Viết hàm **dem(x)** → trả về số thừa số 5 mà số x phân tích được. Vd dem(600) → 3 vì 600 = 2.2.5.5.5 chứa 3 thừa số 5.

| Pascal | C++ |
|---|---|
| <pre>function dem(x:longint):longint;<br>    d:=0;<br>    while x mod 5=0 do<br>        x:=x div 5;<br>        inc(d);<br>    exit(d);</pre> | <pre>int dem(int x)<br>   d=0;<br>   while(x%5==0)<br>     x=x/5;<br>     d++;<br>   return d;</pre> |

Lặp i từ 1 → n, mỗi số i đếm số thừa số 5 i phân tích được và cộng dồn vào biến res.

| Pascal | C++ |
|---|---|
| <pre>res:=0;<br>for i:=1 to n do<br>  res:=res+dem(i);</pre> | <pre>res=0;<br>for(int i=1;i<=n;i++)<br>  res=res+dem(i);</pre> |

**tối ưu hơn**

234! có bao nhiêu thừa số 5

từ 1 đến 234 có 234 / 5 = 46 số chia hết cho 5, mỗi số này sẽ đóng góp 1 thừa 5

từ 1 đến 234 có 234 / 25 = 9 số chia hết cho 25, mỗi số này sẽ cung cấp thêm 1 thừa số 5 nữa

từ 1 đến 234 có 234 / 125 = 1 số chia hết cho 125, số này cung cấp thêm 1 thừa số 5

từ 1 đến 234 có 234 / 625 = 0

tổng số thừa số 5 là 46 + 9 + 1 = 56 (thừa số)

tổng quát, số thừa số x trong N! là

N/x + N/x² + N/x³ + … + N/xᵏ (N/xᵏ = 0)

```
y = x;
while(N/y > 0)
     s = s + N/y;
     y = y * x;
```

**code c++ mau**

```cpp
#include <bits/stdc++.h>
using namespace std;
int n;

int dem(int x){
    int d = 0;
    while (x % 5 == 0){
        x=x/5;
        d++;
    }
    return d;
}
int main(){
    freopen("chuso0.inp","r",stdin);
    freopen("chuso0.out","w",stdout);
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>n;
    int res = 0;
    for (int i = 1; i <= n; i++)
    {
        res += DemThuaSo(i);
    }
    cout<<res;
}
```

> *Ghi chú khi chép lại:* bản gốc gọi `DemThuaSo(i)` nhưng hàm được khai báo tên là `dem`.

## 14. Tìm ước chính phương lớn nhất

### Bài 43. UOCCP – Tìm ước chính phương lớn nhất

Cho số nguyên dương N (N ≤ 10¹²). Tìm ước chính phương lớn nhất của N.

Input: số nguyên dương N.

Output: số lượng số chính phương ≤ N.

| Input | Output | Giải thích |
|---|---|---|
| 48 | 16 | 16 = 4². |

**giải**

**cách 1**

duyệt qua các ước u của N, kiểm tra u có là chính phương không để cập nhật max

```cpp
maxx = 0;
for(int i = 1; i ≤ int(sqrt(n)); i++){
     if(n % i == 0){
          if(sqrt(i)==int(sqrt(i) && i >= maxx) maxx = i;
          if(sqrt(n/i)==int(sqrt(n/i) && n/i >= maxx) maxx = i;
     }
}
cout<<maxx;
```

> *Ghi chú khi chép lại:* bản gốc thiếu dấu `)` trong `int(sqrt(i))` và `int(sqrt(n/i))`; dòng thứ hai nên gán `maxx = n/i`.

**cách 2**

phân tích N thành thừa số nguyên tố

N = p1^k1 \* p2^k2 \* … \* px^kx

với các ki là số chẵn thì ta nhân pi^ki vào biến kết quả res.

nếu ki là số lẻ thì ta nhân pi^(ki – 1) vào res

ví dụ:

4200 = 2³ \* 3¹ \* 5² \* 7 = 2² . 2 . 3 . 5² . 7 = (2 . 5)² . 2 . 3. 7

res = 2² \* 3⁰ \* 5² \* 7⁰ = 100

**code**

```cpp
void pt_tsnt(){
    int i=2;
    while(i<=int(sqrt(n))){
          d = 0;
          k = 1;
          while (n % i == 0){
               n=n/i;
               k = k * i;
               d++;
          }
          if(d % 2 == 0) res = res * k;
          else res = * (k / i);
          i++;
     }
     //if(n>1) cout<<n;
}
```

## 15. Tìm BCNN dưới dạng tích thừa số nguyên tố

Cho dãy a1, a2, …, aN (ai ≤ 10⁶). Gọi P là BCNN(a1, a2, …, aN). Phân tích P thành thừa số nguyên tố.

| Input | Output | Giải thích |
|---|---|---|
| 5<br>8 6 10 50 12 | 2 2 2 3 5 5 | BCNN(4, 6, 10, 50, 36) = 600 |
| 4<br>1000000 999999 999997 999995 | | |

**giải**

sub 1

bcnn(a, b, c) = bcnn(bcnn(a, b), c)

```
p = bcnn(a[1], a[2])
for(int i=3; i <= n; i++){
     p = bcnn(p, a[i]);
}
```

phân tích p thành thừa số nguyên tố

sub 2

áp dụng thuật toán tìm bcnn của lớp 6

```
8  =  2³
6  =  2 . 3
10 =  2 .      5
50 =  2 .      5²
12 =  2² . 3
BCNN = 2³ . 3 . 5² = 600
```

dùng phân tích thừa số nguyên tố bằng sàng
