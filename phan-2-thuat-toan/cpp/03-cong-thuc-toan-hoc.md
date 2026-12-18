# III. THUẬT TOÁN LIÊN QUAN ĐẾN CÔNG THỨC TOÁN HỌC

> Bản gốc: [thuat_toan_NQV.pdf – trang 13](../thuat_toan_NQV.pdf#page=16)

## 1. Tổng dãy số cách đều

### Bài 10. CACHDEU – Tổng cách đều

Cho 3 số nguyên dương **A, B, C**. Tính tổng các số chia hết cho **C** thuộc đoạn **[A, B]**

**Input:** 3 số nguyên dương **A, B, C (1 ≤ A, B, C ≤ 10⁹)**

**Output**: tổng tìm được

**Giới hạn:**
- 75% test có **A, B, C ≤ 1000**
- 25% test không có giới hạn gì thêm.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 2<br>20<br>3 | 63 | 3, 6, 9, 12, 15, 18 |

**giải**

https://youtu.be/yHFsLoqT6ro

**giải sub1**

lặp i từ A đến B

&nbsp;&nbsp;&nbsp;&nbsp;nếu số i chia hết cho C thì

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;cộng dồn vào S

**giải, sub2**

các số chia hết cho C là dãy số cách đều, các số cách nhau C đơn vị

Với dãy số cách đều (cấp số cộng), số sau hơn số trước 1 khoảng cách C đơn vị, ta có:
- số số hạng = (số cuối – số đầu) / khoảng cách + 1
- tổng = (số đầu + số cuối) * số số hạng / 2

Ví dụ dãy 3, 6, 9, 12, 15, 18

số số hạng = (18 – 3) / 3 + 1 = 6

tổng = (3 + 18) * 6 / 2 = 63

quay lại bài toán
- Tìm số đầu ((A – 1) / C * C + C (số chia hết cho C và >= A)
- Tìm số cuối B / C * C (số chia hết cho C và ≤ B)

Áp dụng công thức trên.

**code c++**

```cpp
#include <bits/stdc++.h>
using namespace std;

long long a,b,c,sd,sc,ssh,tong;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);

    cin>>a>>b>>c;
    sd = (a - 1)/c*c + c;
    sc = b/c * c;
    ssh = (sc - sd) / c + 1;
    tong = (sd + sc) * ssh / 2;
    cout<<tong;
}
```

## 2. Tính tổng bằng cách chia 2 dãy

### Bài 11. TODASO – Tổng dãy số

Cho dãy số **1, 2, 4, 5, 7, 8, 10, ....**

**Yêu cầu**: Cho số tự nhiên **N** và tính tổng của **N** số đầu tiên của dãy số trên.

**Input:** Gồm một số tự nhiên **N**.

**Output:** Một số là tổng của **N** số đầu tiên của dãy số trên.

**Giới hạn:**
- 50% test có **N ≤ 10³**
- 50% test có **10³ < N ≤ 10⁸**

**Ví dụ**

| Input | Output | Giải thích |
|---|---|---|
| 3 | 7 | 1 + 2 + 4 = 7 |

**Giải**

Ta chia N phần tử đầu tiên của dãy 1, 2, 4, 5, 7, 8, 10, .... thành 2 dãy con:
- Dãy thứ nhất gồm các phần tử ở vị trí lẻ: 1, 4, 7, 10, … có (N + 1) / 2 phần tử
- Dãy thứ hai gồm các phần tử ở vị trí chẵn: 2, 5, 8, … có N / 2 phần tử

Sử dụng công thức tính tổng dãy số cách đều để tính tổng hai dãy này

```
s1 = 1 + 4 + 7 + 10 + …
ssh = (N + 1) / 2
sc = 1 + 3*(ssh – 1)
s1 = (1 + sc) * ssh / 2

s2 = 2 + 5 + 8 + … (N/2 số hạng)
ssh = n/2
sc = 2 + 3*(ssh – 1)
s2 = (2 + sc)*ssh/2

s = s1 + s2
```

**code c++**

```cpp
#include <bits/stdc++.h>
using namespace std;

long long n,ssh,sc,s1,s2;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);

    cin>>n;
    ssh=(n+1)/2;
    sc=1+3*(ssh-1);
    s1=(1+sc)*ssh/2;

    ssh=n/2;
    sc=2+3*(ssh-1);
    s2=(2+sc)*ssh/2;
    cout<<s1+s2;
}
```

## 3. Đếm số lượng bội

### Bài 12. DEMBOI1 – Đếm bội

Cho 2 số **m, n (1 ≤ m ≤ n ≤ 10¹⁸)**. Đếm xem có bao nhiêu số nguyên dương **≤ n** và chia hết cho **m.**

**Input:**
- dòng đầu ghi số **T** là số lượng test **(T ≤ 10⁶)**
- **T** dòng sau, mỗi dòng ghi 2 số **n, m (1 ≤ m ≤ n ≤ 10¹⁸)**

**Output**: ứng với mỗi test ghi kết quả bài test

**Giới hạn:**
- 75% số test có **T ≤ 100; m ≤ n ≤ 10⁶.**
- 25% số test không có ràng buộc. **(T ≤ 10⁶; 1 ≤ m ≤ n ≤ 10¹⁸)**

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 3<br>10 3<br>40 8<br>104 5 | 3<br>5<br>20 | 3, 6, 9<br>8, 16, 24, 32, 40 |

**giải**

**sub 1**

```
d = 0
for(int i=1; i ≤ n; i++)
    if(i % m == 0) d++;
```

**sub 2**

số lượng số nguyên dương ≤ N và chia hết cho m chính là n chia lấy thương cho m

Ví dụ: số lượng các bội của 7 mà ≤ 50 là 50 / 7 = 7

**Code**

```cpp
#include <bits/stdc++.h>
using namespace std;

long long d, m, n,t;

int main(){
    cin>>t;
    for(int i=1;i<=t;i++){
        cin>>n>>m;
        d = n / m;
        cout<<d<<endl;
    }
}
```

## 4. Đếm số lượng số chia x dư k trong phạm vi từ 1 đến n

công thức ans = (n - k) // x + 1

## 5. Đếm số phần tử trong đoạn [L, R]

### Bài 13. CHIAHET2 – Chia hết

Cho ba số nguyên dương **k, a, b**.

**Yêu cầu:** Cho biết ***số lượng*** số nguyên dương **x (a ≤ x ≤ b)** sao cho **x** chia hết cho **k.**

**Input:** chứa 3 số nguyên dương **k, a, b (1 ≤ k, a, b ≤ 10¹⁸; a ≤ b).**

**Output:** duy nhất số nguyên dương thỏa mãn yêu cầu bài toán.

**Ràng buộc dữ liệu:**
- 40% test tương ứng với: **1 ≤ k, a, b ≤ 32000;**
- 40% test tương ứng với: **1 ≤ k, a, b ≤ 10⁹, 0 ≤ b – a ≤ 10⁶;**
- 20% test tương ứng với: **1 ≤ k, a, b ≤ 10¹⁸.**

**Ví dụ:**

| Input | Output | Giải thích: |
|---|---|---|
| 3<br>6<br>14 | 3 | Với k = 3, a = 6, b = 14:<br>Có tất cả 3 số thỏa mãn yêu cầu bài toán là 6, 9, 12. |

**giải sub1,2**

duyệt i từ a đến b

&nbsp;&nbsp;&nbsp;&nbsp;nếu i chia hết cho k thì

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;tăng biến đếm

**code sub1, 2, c++,**

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long L, R, X;
    cin >> a >> b >> k;

    // Duyệt từ a đến b để đếm số lượng số chia hết cho k
    long long count = 0;
    for (long long i = a; i <= b; i++) {
        if (i % k == 0) {
            count++;
        }
    }

    cout << count << endl;
    return 0;
}
```

> *Ghi chú khi chép lại:* bản gốc khai báo `L, R, X` nhưng lại dùng `a, b, k` (chưa khai báo) — cần khai báo `long long a, b, k;`.

**giải sub2, dễ, tìm số lượng bội, đoạn con**

gọi slb(n) là số lượng bội của k thuộc đoạn [1..n]

slb(n) = n / k.

số lượng bội của k thuộc đoạn [a…b] là slb(b) – slb(a – 1)

Độ phức tạp: O(1).

**code c++, 2022 ts10 brvt**

```cpp
#include <bits/stdc++.h>
using namespace std;

int main(){
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    long long a, b, k;
    cin >> k >> a >> b;
    cout<<b/k - (a-1)/k;
}
```

## 6. Bao hàm – loại trừ

### Bài 14. DEMBOI – Bội của 3 hoặc 5

Cho số **N** nguyên dương **(1 ≤ N ≤ 10¹⁰).**

**Yêu cầu:** Đếm số lượng số nguyên dương là bội của **3** hoặc **5** trong phạm vi từ **1** đến **N.**

**Input:**
- Dòng thứ nhất chứa số nguyên **T (1 ≤ T ≤ 100)** cho biết số bộ dữ liệu đầu vào;
- Tiếp theo **T** dòng, mỗi dòng chứa một số nguyên dương **N.**

**Output:** Gồm **T** dòng, mỗi dòng tương ứng với mỗi bộ dữ liệu đầu vào, in ra kết quả bài toán.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 3<br>3<br>5<br>10 | 1<br>2<br>5 | Trong các số từ **1** đến **N**, số nào chia hết cho **3** hoặc **5** hoặc chia hết cho cả hai số đó thì đếm. In ra tổng số lượng số đếm được |

**Giới hạn:**
- 90% số điểm của bài ứng với các bộ dữ liệu vào có giới hạn **1 ≤ N ≤ 10⁶**;
- 10% số điểm của bài ứng với các bộ dữ liệu vào có giới hạn **10⁶ < N ≤ 10¹⁰**.

**giải, đếm bội, tập hợp**

Tính số lượng số chia hết cho 3 hoặc 5 từ 1 đến N bằng cách sử dụng công thức:

Số lượng số chia hết cho 3: ⌊N/3⌋

Số lượng số chia hết cho 5: ⌊N/5⌋

Số lượng số chia hết cho cả 3 và 5 (tức là 15): ⌊N/15⌋

kết quả =⌊N/3⌋+⌊N/5⌋−⌊N/15⌋

**code**

```cpp
#include <bits/stdc++.h>
using namespace std;

long long solve() {
    long long N;
    cin >> N;
    return (N / 3) + (N / 5) - (N / 15);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        cout << solve() << '\n';
    }
    return 0;
}
```

## 7. Chữ số cuối cùng của lũy thừa

### Bài 15. CSCC – Chữ số cuối cùng

Thầy Vinh rất thích các bài toán về lũy thừa. Hôm nay thầy ra cho lớp chuyên Tin khối THCS đề toán sau: "Cho 1 số *N*, in ra chữ số cuối của phép lũy thừa ***1378*** mũ *N* ".

Hãy giúp các bạn đó nhé!

**Input:** Gồm 1 dòng duy nhất chứa số ***n (0 ≤ n ≤ 10⁹).***

**Output:** In ra chữ số cuối của giá trị ***1378ⁿ.***

**Giới hạn:**
- 25% test có n ≤ 6
- 75% test không có giới hạn gì thêm

**Ví dụ**

| Input | Output | Giải thích |
|---|---|---|
| 1 | 8 | chữ số cuối của 1378¹ = 1378 là 8. |
| 2 | 4 | chữ số cuối của 1378² = 1378·1378 = 1898884 là 4. |

**giải, sub1**

Tính s = 1378ⁿ

Tìm chữ số cuối = s%10

**code sub1, c++**

```cpp
#include<bits/stdc++.h>
using namespace std;

long long n,s;

int main(){
    cin>>n ;
    s=1;
    for(int i=1;i<=n;i++) s=s*1378;
    cout<<s%10;
}
```

**giải sub2**

Vì chỉ cần lấy chữ số cuối cùng nên ta cũng chỉ quan tâm chữ số 8 cuối cùng của số 1378

1378¹ tận cùng là 8

…..8² tận cùng là 4 (8 × 8 = 64, lấy chữ số 4)

…..8³ tận cùng là 2 (4 × 8 = 32, lấy chữ số 2)

…..8⁴ tận cùng là 6 (2 × 8 = 16, lấy chữ số 6)

…..8⁵ tận cùng là 8 (6 × 8 = 48, lấy chữ số 8)

…..8⁶ tận cùng là 4 (8 × 8 = 64, lấy chữ số 4)

…..8⁷ tận cùng là 2 (4 × 8 = 32, lấy chữ số 2)

…..8⁸ tận cùng là 6 (2 × 8 = 16, lấy chữ số 6)

**Nhận xét**: chữ số cuối chỉ là 4 chữ số 8, 4, 2, 6 lặp lại. Ta xét 4 trường hợp. Chú ý xét riêng trường hợp đặc biệt n = 0 thì 1378⁰ = 1

**Code c++**

```cpp
#include<bits/stdc++.h>
using namespace std;

int n;

int main(){
    cin>>n ;
    if (n==0) cout<<"1";
    else{
       int a = n%4;
       if(a == 0) cout<<6;
       if(a == 1) cout<<8;
       if(a == 2) cout<<4;
       if(a == 3) cout<<2;
    }
}
```

## 8. Đếm số lượng chữ số của dãy 1234…n

### Bài 16. DEMCS2 – Đếm chữ số

Cho số **n (n ≤ 10¹²).** Cho biết dãy số **123…9101112…n** (\*) có bao nhiêu chữ số?

**Input:** Gồm số nguyên dương **n (n ≤ 10¹²)**

**Output**: ghi số lượng chữ số của dãy.

**Giới hạn:**
- 50% số test có **n ≤ 10⁶**

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 12 | 15 | Dãy gồm 15 chữ số<br>123456789101112 |

**Giải, sub1**

Lặp i từ 1 đến n

&nbsp;&nbsp;&nbsp;&nbsp;Đếm số lượng chữ số của số nguyên i

&nbsp;&nbsp;&nbsp;&nbsp;Cộng dồn vào biến tổng

**Giải, sub2**

Ta nhận thấy rằng:

+ Với n có 1 chữ số: số lượng chữ số =n-1+1=1(n+1)-1

+ Với n có 2 chữ số: số lượng chữ số=2(n-9)+9=2n-9=2n+2-11=2(n+1)-11

+ Với n có 3 chữ số: số lượng chữ số=3(n-99)+2(99-9)+9= 3n-99-9=3n+3-111=3(n+1)-111

……….

Tổng quát khi n có k chữ số thì:

Số lượng chữ số = k*(n+1) - 111…1 (k chữ số 1)

**Code c++**

```cpp
#include <bits/stdtr1c++.h>
using namespace std;

long long n,n1,k,s;

int main(){
     cin>>n;
     n1=n;
     k=0;
     while(n1>0){
          n1=n1/10;
          k++;
     }
     s=0;
     for(int i=1;i<=k;i++) s=s*10+1;
     cout<<k*(n+1)-s;
}
```

> *Ghi chú khi chép lại:* bản gốc ghi `#include <bits/stdtr1c++.h>`, đúng là `#include <bits/stdc++.h>`.

## 9. Chu kỳ

### Bài 17. TIMSO2 – Tìm số trong dãy

Cho một dãy gồm tất cả các số nguyên dương lẻ không chia hết cho 5 và được sắp xếp tăng dần: **1, 3, 7, 9, 11, 13, 17, 19, 21, ...**

**Yêu cầu***:* Cho trước một số nguyên dương **K**, hãy tìm số hạng thứ **K** của dãy số trên.

**Input***:* một số tự nhiên **K (K ≤ 10⁹).**

**Output***:* ghi số hạng thứ **K** tìm được.

**Giới hạn:**
- 75% test có **K ≤ 100**
- 25% test có **100 < K ≤ 10⁹.**

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 5 | 11 | 1, 3, 7, 9, **11**, 13, 17, 19, 21, ... |

**giải py, sub1**

video timso2 sub1 py https://youtu.be/ZkOFj2cjzSk

```
1,    3,    7,    9,   11,   13,   17,   19,   21, ...
  +2    +4    +2    +2    +2    +4    +2
```

Sinh ra từng số của dãy cho đến số thứ K

nếu số trước tận cùng là 3

&nbsp;&nbsp;&nbsp;&nbsp;số sau = số trước + 4

nếu không

&nbsp;&nbsp;&nbsp;&nbsp;số sau = số trước + 2

**code py, sub1**

```python
k = int(input())
a = 1
for i in range(2,k+1):
    if a % 10 == 3:
        a = a + 4
    else:
        a = a + 2
print(a)
```

**giải py, sub2**

video timso2 sub2 py https://youtu.be/cCd8hE4NU3M

<u>1, 3, 7, 9,</u> &nbsp;&nbsp; <u>11, 13, 17, 19,</u> &nbsp;&nbsp; <u>21, 23, 27, 29</u> &nbsp;&nbsp; 31, 33, 37, 39

Nhận xét: cứ 10 đơn vị ta tạo được 4 số trong dãy.

Nếu k chia hết cho 4, công thức tính số hạng thứ k là:

a = (k // 4) * 10 – 1

ví dụ: k = 12, số hạng thứ 12 là (12 // 4) * 10 – 1 =29

Nếu k không chia hết cho 4, công thức tính số hạng thứ k là:

a = (k // 4) * 10 + phần đơn vị còn thiếu

nếu k chia 4 dư 1, phần đơn vị còn thiếu là 1

nếu k chia 4 dư 2, phần đơn vị còn thiếu là 3

nếu k chia 4 dư 3, phần đơn vị còn thiếu là 7

ví dụ: k = 15, rơi vào trường hợp chia 4 dư 3

a = (15 // 4) * 10 + 7 = 37

**code py, sub2**

```python
k = int(input())

if k % 4 == 0:
    a = (k // 4) * 10 - 1
else:
    if k % 4 == 1:
        a = (k // 4) * 10 + 1
    if k % 4 == 2:
        a = (k // 4) * 10 + 3
    if k % 4 == 3:
        a = (k // 4) * 10 + 7
print(a)
```

## 10. Sinh hoán vị

### Bài 18. TONGHV – Tổng của các hoán vị

Cho trước một số tự nhiên **x** có **n** chữ số và không có hai chữ số nào giống nhau. Người ta thay đổi trật tự các chữ số của số **x** cho nhau để được số tự nhiên mới cũng có **n** chữ số và mỗi số mới này được gọi là một hoán vị của số **x**.

**Yêu cầu**: Tính tổng của số **x** và tất cả các hoán vị của **x**.

**Input**: một số nguyên dương **x**

**Output**: Ghi số nguyên **m** thỏa mãn yêu cầu của đề bài.

**Giới hạn:**
- Có 30% test tương ứng với **x ≤ 10³**.
- Có 20% test tương ứng với **x ≤ 10⁵**.
- Có 30% test tương ứng với **x ≤ 10⁸**.
- Có 20% test tương ứng với **x ≤ 10¹⁰**.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 123 | 1332 | Tổng của số 123 và các hoán vị của nó là: 123 + 132 + 213 + 231 + 312 + 321 = 1332 |

**Giải, next_permutation**

Đọc số x dạng xâu để sinh ra các hoán vị

Với mỗi hoán vị chuyển thành dạng số và cộng dồn vào tổng

**Code**

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    // Sắp xếp để bắt đầu từ hoán vị nhỏ nhất
    sort(s.begin(), s.end());

    long long total = 0;

    do {
        long long val = 0;
        for (char c : s) {
            val = val * 10 + (c - '0');
        }
        total += val;
    } while (next_permutation(s.begin(), s.end()));

    cout << total;
    return 0;
}
```

## 11. Tìm kiếm nhị phân giá trị

### Bài 19. XEPHINH – Xếp hình

Rằm tháng tám đang đến gần, Ban tổ chức hội thi Tin học trẻ cũng đang lên kế hoạch trang trí địa điểm thi theo chủ đề Trung thu.

Có **N** que tính với độ dài bằng nhau. Người ta dùng các que tính đó để xếp thành tháp lục giác và cho ban tổ chức biết tháp lục giác hoàn thiện có chiều cao lớn nhất là bao nhiêu. Chú ý: có thể sẽ có những que tính thừa.

**Input**: ghi số tự nhiên **N** là số que tính **(N ≤ 10⁹)**

**Output:** Số tầng cao nhất có thể xếp được

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 15 | 2 | ![tháp 2 tầng](../hinh/xephinh-15.png)<br>sử dụng hết 15 que tính để xếp thành tháp lục giác có chiều cao bằng 2. |
| 32 | 3 | ![tháp 3 tầng](../hinh/xephinh-32.png)<br>chỉ sử dụng hết 27 que tính, còn dư 5 que không thể xếp thêm một tầng nữa |

**giải**

| Số tầng | tổng số que |
|---|---|
| 0 | 0 |
| 1 | 0 + **6** = 6 |
| 2 | 6 + **9** = 15 |
| 3 | 15 + **12** = 6 + 9 + 12 = 27 |
| 4 | 27 + **15** = 6 + 9 + 12 + 15 = 42 |
| 5 | 42 + **18** = 6 + 9 + 12 + 15 + 18 = 60 |

**Nhận xét:** mỗi lần xây thêm 1 tầng, ta cần số que nhiều hơn so với số que cần thêm để xây tầng trước đó là 3.

dùng vòng lặp để mô tả lại việc xây tháp, mỗi lần lặp ta xây thêm 1 tầng, cập nhật tổng số que và số que cần thêm để xây tầng tiếp theo. vòng lặp dừng lại khi tổng số que vượt quá N.

**code scratch**

```
khi bấm vào cờ xanh
hỏi N = ? và đợi
đặt N thành trả lời
đặt i thành 6
đặt M thành 0
đặt S thành 0
lặp lại cho đến khi S + i > N
    đặt S thành S + i
    đặt M thành M + 1
    đặt i thành i + 3
nói M
```

**code py**

```python
n=int(input())
i=6
m=0
s=0
while s+i<=n:
    s=s+i
    m=m+1
    i=i+3
print(m)
```

**code c++**

```cpp
#include <bits/stdc++.h>
using namespace std;
#define ll long long

ll n,i,m,s;

int main(){
     cin>>n;
     i=6;
     m=0;
     s=0;
     while(s+i<=n){
          s=s+i;
          m=m+1;
          i=i+3;
     }
     cout<<m;
}
```

**giải**

| Số tầng | tổng số que |
|---|---|
| 0 | 0 |
| 1 | 0 + **6** = 6 |
| 2 | 6 + **9** = 15 |
| 3 | 15 + **12** = 6 + 9 + 12 = 27 |
| 4 | 27 + **15** = 6 + 9 + 12 + 15 = 42 |
| 5 | 42 + **18** = 6 + 9 + 12 + 15 + 18 = 60 |

**Nhận xét:** số que ở tầng x là 6 + 9 + … + 3\*(x + 1)

= [6 + 3\*(x+1)]\*x/2

= (9+3\*x)\*x/2

= 3\*(3+x)\*x/2

dùng tìm kiếm nhị phân giá trị để tìm tầng cao nhất có thể xây mà tổng số que không vượt quá n.

**code c++**

```cpp
#include<bits/stdc++.h>
long long L,R,n,res,m   ;

bool check(long long x){
    long long s=3*(3+x)*x/2;
    if(s<=n) return true;
    else return false;
}

int main() {
    cin.tie(0)->sync_with_stdio(0); cout.tie(0);
    cin>>n;
    L=0;R=1e9;
    while(L<=R){
        m=(L+R)/2;
        if(check(m)==true){
            res=m;
            L=m+1;
        }
        else R=m-1;
    }
    cout<<res;

}
```

> *Ghi chú khi chép lại:* bản gốc thiếu dòng `using namespace std;` sau `#include`.

## 12. Sinh số đối xứng

### Bài 20. XDX – Số đối xứng

Số đối xứng là số đọc từ trái sang phải hay từ phải sang trái đều giống nhau.

Ví dụ: 12321, 634436 là các số đối xứng. 123123, 1010 thì không là đối xứng.

Cho số nguyên dương **N (N ≤ 10¹⁰)**. Tìm số lượng số đối xứng **≤ N.**

**Input:** ghi số nguyên dương **N (N ≤ 10¹⁰)**

**Output**: số lượng số đối xứng tìm được.

**Ràng buộc:**
- 50% số test có N ≤ 10⁴.
- 50% số test có N ≤ 10¹⁰.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 150 | 23 | 1, 2, 3, 4, 5, 6, 7, 8, 9, 11, 22, 33, 44, 55, 66, 77, 88, 99, 101, 111, 121, 131, 141 |

**giải**

video xdx c https://youtu.be/LRmE_2OrkM0

**Cách đơn giản**

Lặp các số i từ 1 đến N, với mỗi số

&nbsp;&nbsp;&nbsp;&nbsp;kiểm tra tính đối xứng để tăng biến đếm

**code c++**

```cpp
bool ktdx(long long x){
     long long x1 = x, y = 0;
     while(x > 0){
          y = y * 10 + (x % 10);
          x = x / 10;
     }
     if(y == x1) return true;
     return false;
}

void giai(){
     long long d = 0;
     for(int i = 1; i <= n; i++)
          if(ktdx(i) == true) d++;
     cout<<d;
}
```

**Cách tối ưu**

NX: Với mỗi số nguyên i có k chữ số, ta có thể tạo ra 2 số đối xứng có 2\*k và 2\*k – 1 chữ số.

Ví dụ: i = 13, có thể tạo ra 2 số 1331 và <u>13</u>1.

i = 5361, tạo ra 2 số 53611635 và 5361635

Gọi scs là số chữ số của N.

Duyệt i từ 1 đến 10^(scs/2), với mỗi giá trị i:

&nbsp;&nbsp;&nbsp;&nbsp;Sinh ra 2 số đối xứng

&nbsp;&nbsp;&nbsp;&nbsp;Kiểm tra số nào ≤ N thì lấy

**code c++**

```cpp
long long dx1(long long x){
     long long y = x;
     while(x > 0){
          y = y * 10 + (x % 10);
          x = x / 10;
     }
     return y;
}

long long dx2(long long x){
     long long y = x;
     x = x / 10;
     while(x > 0){
          y = y * 10 + (x % 10);
          x = x / 10;
     }
     return y;
}

void giai(){
     int k = scs(n) / 2;
     int s = 1;
     for(int i=1;i<=k;i++) s = s * 10;
     for(int i = 1; i <= s;i++){
          long long so1 = dx1(i);
          if(so1 <= n) d++;
          long long so2 = dx2(i);
          if(so2 <= n) d++;
          else break;
     }
     cout<<d;
}
```

> *Ghi chú khi chép lại:* vòng lặp `i` chỉ chạy tới 10^(scs/2) nên **thiếu số** khi N có số chữ số lẻ (ví dụ N = 150 cho ra 19, đúng là 23; N = 999 cho ra 19, đúng là 108). Cần cho `i` chạy tới 10^⌈scs/2⌉ − 1, tức `int k = (scs(n) + 1) / 2;` (bản Python đã sửa).
