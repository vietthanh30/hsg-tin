# XI. VÉT CẠN QUAY LUI

> Bản gốc: [thuat_toan_NQV.pdf – trang 95](../thuat_toan_NQV.pdf#page=98)

## 1. vét for (a1)

### Bài 55. RUTTIEN1 – Rút tiền 1

Một máy ATM có **4** loại tiền với mệnh giá **a** đồng, **b** đồng, **c** đồng, **d** đồng số lượng không giới hạn. Hãy liệt kê tất cả các cách rút được **m** đồng với **4** loại tiền nói trên.

Ví dụ: **m = 5** đồng, ta có **4** loại tiền với mệnh giá **1** đồng, **2** đồng, **3** đồng, **4** đồng thì một cách đổi hợp lệ là: **1** tờ **1** đồng, **2** tờ **2** đồng, **0** tờ **3** đồng, **0** tờ **4** đồng.

**Input**: 5 số **m, a, b, c, d (0 ≤ m ≤ 100, 1 ≤ a, b, c, d ≤ m)**

**Output**:
- Mỗi dòng thể hiện một cách đổi gồm 4 số **x₁, x₂, x₃, x₄** tương ứng với số tờ mệnh giá **a, b, c, d** đồng.
- Dòng cuối cùng in số cách đổi. (nếu chấm bài chỉ in dòng cuối)

**Ví dụ:**

| Input | Output |
|---|---|
| 5 1 2 3 4 | 0 1 1 0<br>1 0 0 1<br>1 2 0 0<br>2 0 1 0<br>3 1 0 0<br>5 0 0 0<br>6 |

**Giải VETFOR**

https://youtu.be/01ACxYIuOr4

<u>**Thuật toán**</u>

Ta sử dụng chiến lược vét cạn: xét tất cả các trường hợp có thể.

Xét tất cả các giá trị có thể của x₁

&nbsp;&nbsp;&nbsp;&nbsp;Với mỗi x₁, xét tất cả giá trị có thể của x₂

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Với mỗi x₁, x₂, xét tất cả giá trị có thể của x₃

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Với mỗi x₁, x₂, x₃ xét tất cả giá trị có thể của x₄

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Nếu bộ (x₁, x₂, x₃, x₄) thỏa điều kiện thì in ra 1 cách.

```pascal
for x1:=0 to m div a do
     for x2:=0 to m div b do
          for x3:=0 to m  div c do
               for x4:=0 to m div d do
                    if x1*a + x2*b + x3*c + x4*d = m then
                         writeln(x1,' ',x2, ' ',x3, ' ',x4);
                         inc(d);
```

Đặc điểm của bài toán:

&nbsp;&nbsp;&nbsp;&nbsp;+ Nghiệm là một tập x = (x₁, x₂, x₃, x₄).

&nbsp;&nbsp;&nbsp;&nbsp;+ Thành phần xᵢ có một tập hữu hạn các khả năng Sᵢ.

&nbsp;&nbsp;&nbsp;&nbsp;+ Điều kiện nghiệm

Chi phí của thuật toán là (m div a)\*(m div b)\*(m div c)\*(m div d).

Ta nhận thấy chiến lược vét cạn có ưu điểm là đơn giản và có thể tìm ra tất cả các kết quả dễ dàng. Tuy nhiên nhược điểm lớn nhất là chi phí quá lớn do phải xét tất cả các khả năng của từng thành phần. Để giảm bớt chi phí, người ta thường đặt vào thuật các các "cận" để giảm bớt số khả năng phải xét của từng thành phần, do đó giúp giảm độ phức tạp của thuật toán.

```pascal
For x1:=0 to m div a do
     For x2:=0 to (m – x1*a) div b do
          For x3:=0 to (m – x1*a – x2*b) div c do
               if (m – x1*a – x2*b – x3*c) mod d = 0 then
                    x4:= (m – x1*a – x2*b – x3*c) div d
                    Writeln(x1,' ',x2,' ',x3,' ',x4);
                    inc(d);
```

**code pascal mau**

https://ideone.com/Ha6T4h

```pascal
var m,a,b,c,d,x1,x2,x3,x4,dem:longint;

procedure solve;
begin
    for x1:=0 to m div a do
        for x2:=0 to (m - x1*a) div b do
            for x3:=0 to (m - x1*a - x2*b) div c do
                if (m - x1*a - x2*b - x3*c) mod d = 0 then
                begin
                    x4:=(m - x1*a - x2*b - x3*c) div d;
                    //writeln(x1,' ',x2,' ',x3,' ',x4);
                    inc(dem);
                end;
    write(dem);
end;

begin
    assign(input,'ruttien1.inp');reset(input);
    assign(output,'ruttien1.out');rewrite(output);
    readln(m,a,b,c,d);
    solve;
    close(input);close(output);
end.
```

**Code c mẫu**

```cpp
#include<bits/stdc++.h>
using namespace;
int a,b,c,d,m,s,x1,x2,x3,x4;
int main()
{
    //freopen("RUTTIEN1.inp","r",stdin);
    //freopen("RUTTIEN1.out","w",stdout);
    cin>>m>>a>>b>>c>>d;
    int S=0;
    for(x1=0;i<=m/a;x1++)
        for(x2=0;j<=(m-x1*a)/b;x2++)
            for(int x3=0;x3<=(m-x1*a-x2*b)/x3;x3++)
              if((m-x1*a-x2*b-x3*c)%d==0)
              {
                   x4=((m-x1*a-x2*b-x3*c)%d;
                   s++;
              }
    cout<<s;
}
```

> *Ghi chú khi chép lại:* đoạn code C++ giữ nguyên như bản gốc, có nhiều lỗi (`using namespace;` thiếu `std`, vòng lặp dùng biến `i`, `j` chưa khai báo thay vì `x1`, `x2`, chia cho `x3` thay vì `c`, …). Bản Pascal phía trên là bản đúng.

## 2. Vét quay lui

### Bài 56. ---- RUTTIEN2 – Rút tiền 2 (t11d2)

Có **n** loại tiền với mệnh giá **a₁** đồng, **a₂** đồng, …, **aₙ** đồng. số lượng không giới hạn. Hãy liệt kê tất cả các cách đổi **m** đồng với **n** loại tiền nói trên.

**Input:**
- dòng đầu gồm 2 số **m** và **n (0 ≤ m ≤ 100; 1 ≤ n ≤ 10)**
- **n** dòng sau, dòng thứ i là một số nguyên dương biểu diễn mệnh giá loại tiền thứ **i. (0 < aᵢ ≤ m)**

**Output**: xuất ra số cách đổi.

| Input | Output |
|---|---|
| 5 4<br>1<br>2<br>3<br>4 | 6 |

**Giải LIETKE**

Tìm bộ (x₁, x₂, …, xₙ) với xi là số tờ tiền có mệnh giá ai sao cho x₁\*a₁+x₂\*a₂+…xₙ\*aₙ = m

**2. Nghe giảng:** https://youtu.be/G9FO7VDzGmQ

**3. Code mẫu:** Pascal https://ideone.com/Mnlpct | C++ https://ideone.com/5WCyb8

Ta cũng sử dụng chiến lược vét cạn như bài trên. Một cách chọn là một tập x = (x₁, x₂, …, xₙ). xᵢ là số lượng của loại tiền thứ i. Ta sử dụng chiến lược vét cạn.

> Xét tất cả các giá trị có thể của x₁
> &nbsp;&nbsp;&nbsp;&nbsp;Với mỗi x₁, xét tất cả giá trị có thể của x₂
> &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Với mỗi x₁, x₂, xét tất cả giá trị có thể của x3
> &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;…..
> &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Với mỗi x₁, x₂, …, xₙ₋₁ xét tất cả giá trị có thể của xₙ
> &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Nếu bộ (x₁, x₂, …, xₙ) thỏa điều kiện thì được 1 cách.

Tuy nhiên ta không thể sử dụng n vòng for lồng nhau như bài trên để cài đặt thuật toán. Một cách sử dụng đệ quy như sau:

```
3 6 2 3 …    x
1 2 5 10 20 50              75
void vet(int i)              //Vét các giá trị mà xi có thể nhận
     for(int j=0; j <= (m – s) / ai; j++)  //Xet tat ca các gia tri có the cua xi
          xi = j;  s = s + j*a[i]; //ghi nhan gia tri cho xi, cập nhật tổng tiền s
          if (i == n) then          //da ghi nhan thanh phan cuoi cung xn
               if (s  == m)  //cach hop le
                    inc(d)
          else vet(i+1);            //chuyen qua vet thanh phan tiep theo xi+1
          s = s – j*a[i];           //loai bo kha nang j hien tai, chuyen qua j moi
int giai()
     vet(1);
```

Tổng quát, thuật toán vét cạn thường được dùng bằng mô hình đệ quy như sau:

```
Procedure Vet(i);//xay dung thanh phan thu i
Begin
<Xác định tap gia tri co the Si>;
For (xi thuộc Si) do
     begin
     <ghi nhận thành phần thứ i>;
     If (tìm thấy nghiệm) then <Đưa ra nghiệm>
     Else Vet(i+1);
     <Loại thành phần thứ i>
     End;
End;
```

Để sử dụng thuật toán quay lui vét cạn, ta phải :
- Tìm cách biểu diễn nghiệm của bài toán dưới dạng một dãy các phần tử.
- Ở mỗi lần xây dựng thành phần thứ i. Ta phải xác định tập các khả năng Si của nó.
- Tìm điều kiện để một dãy đã chọn là nghiệm của bài toán.

**Code c mẫu**

https://ideone.com/5WCyb8

```cpp
#include<bits/stdc++.h>
using namespace std;
int n,k,d=0,s=0;
int a[101],x[101];
void nhap()
{
cin>>m>>n;
     for(int i=0;i<n;i++) cin>>a[i];
}
void vet(int i)
{
    for(int j=0;j<=((m-s)/a[i]);j++)
    {
        x[i]=j;
        s=s+x[i]*a[i];
        if(i==n)
        {
            if(s==m) d++;
        }
        else vet(i+1);
        s=s-x[i]*a[i];
    }
}
int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    freopen("RUTTIEN2.inp","r",stdin);
    freopen("RUTTIEN2.out","w",stdout);
    vet(1);
    cout<<d;
}
```

> *Ghi chú khi chép lại:* bản gốc chưa khai báo biến `m`, và `main()` chưa gọi `nhap()`; mảng được đọc từ chỉ số 0 nhưng `vet(1)` duyệt từ 1.

**code pascal mau**

https://ideone.com/Mnlpct

```pascal
const fin='ruttien2.inp';fon='ruttien2.out';
var
   m,n,s,d:longint;
   a,x:array[1..1000] of longint;

procedure vet(i:longint);
var j,k:longint;
begin
    for j:=0 to (m - s) div a[i] do //Xet tat ca cac gia tri co the cua xi
    begin
        x[i] := j;
        s:=s + j*a[i];   //ghi nhan gia tri cho xi, cap nhat tong tien s
        if i=n then
        begin
            if s  = m then //cach hop le
            begin
                //for k:=1 to i do write(x[k],' ');
                //writeln;
                inc(d);
            end
        end
         else vet(i+1);       //chuyen qua vet thanh phan tiep theo xi+1
         s:=s - j*a[i];       //loai bo kha nang j hien tai, chuyen qua j moi
     end;
end;

procedure solve;
var i:longint;
begin
readln(m,n);
for i:=1 to n do readln(a[i]);
s:=0;d:=0;
vet(1);
write(d);
end;

begin
assign(input,fin);reset(input);
assign(output,fon);rewrite(output);
solve;
close(input);close(output);
end.
```

(a₁, a₂, .., aₘ)

(1, 3, 5, 2, 4)

[0,0,0,0,1] → {4}

[1,0,1,1,0] → {1, 5, 2}

### Bài 57. RUTTIEN3 – Rút tiền 3

Trong máy ATM chỉ còn đúng n tờ tiền mệnh giá **a₁, a₂, …, aₙ** đồng. Hãy cho biết có bao nhiêu cách để có thể rút được **m** đồng.

**Input:**
- Dòng đầu gồm 2 số **m** và **n (0 ≤ m ≤ 1000; 1 ≤ n ≤ 50)**
- **n** dòng sau, dòng thứ **i** là một số nguyên dương biểu diễn mệnh giá tờ tiền thứ **i. (0 < aᵢ ≤ m)**

**Output**: xuất ra số cách rút.

| Input | Output |
|---|---|
| 390 10<br>200<br>10<br>20<br>20<br>50<br>50<br>50<br>50<br>100<br>100 | 16 |

**giải**

https://youtu.be/YALGVg1JTsY

<u>**Thuật toán**</u>

Giả sử mỗi lần ta rút một tờ tiền, và rút đến khi ≥ m thì dừng lại. Vì thứ tự rút không quan trọng nên ta ưu tiên rút từ trái sang phải. Tức tờ rút sau có thứ tự lớn hơn tờ rút trước.
- Nghiệm x = (x[1], x[2], …), x[i] = j nghĩa là lần chọn thứ i ta chọn tờ tiền thứ j (mệnh giá a[j])
- Tập khả năng: x[i] = j, j = x[i-1]+1 … n.
- Dừng đệ quy: s ≥ m, s = m là nghiệm

<u>**Cài đặt**</u>

| Pascal | C++ |
|---|---|
| <pre>procedure vet(i:longint);<br>  for j:=x[i-1]+1 to n do<br>    x[i]:=j;<br>    s:=s+a[j];<br>    if s>=m then<br>        if s=m then inc(d);<br>    else vet(i+1);<br>    s:=s-a[j];</pre> | <pre>void vet(int i)<br>    for(int j=x[i-1]+1;j<=n;j++)<br>        x[i]=j;<br>        s=s+a[j];<br>        if(s>=m){<br>            if(s==m) d++;<br>        }<br>        else vet(i+1);<br>        s=s-a[j];</pre> |

**Code c mẫu**

```cpp
#include<bits/stdc++.h>
using namespace std;
int m,n, s=0,d=0;;
int x[101], a[101];
void nhap()
{
     cin>>m>>n;
     for(int i=0;i<n;i++) cin>>a[i];
}
void vet(int i)
{
    for(int j=0;j<=1;j++)
    {
        x[i]=j;
        s=s+x[i]*a[i];
        if(i==n)
        {
            if(s==m) d++;
        }
        else vet(i+1);
            s=s-x[i]*a[i];
    }
}
int main()
{
    freopen("RUTTIEN3.inp","r",stdin);
    freopen("RUTTIEN3.out","w",stdout);
    vet(1);
    cout<<d;
}
```

> *Ghi chú khi chép lại:* bản gốc chưa gọi `nhap()` trong `main()`, và đọc mảng từ chỉ số 0 trong khi `vet(1)` duyệt từ 1 (cùng lỗi như RUTTIEN2). Code này cài theo cách "chọn / không chọn từng tờ" (j = 0..1), khác với cách chọn tờ có chỉ số tăng dần mô tả ở trên — cả hai đều đúng ý tưởng.

### Bài 58. RUTTIEN4 – Rút tiền 4

Trong máy ATM có **n** tờ tiền có mệnh giá **a₁, a₂, …, aₙ** (đồng). Bạn Nam muốn rút một số tiền là **m** đồng. Cho biết có bao nhiêu cách rút khác nhau có xét đến thứ tự rút.

**Ví dụ**: trong máy có 4 tờ mệnh giá **1, 2, 3, 4** đồng, cần rút ra **6** đồng. Thì cách rút **(1, 2, 3)** (lần đầu rút tờ mệnh giá **1**, lần thứ 2 rút tờ mệnh giá **2** đồng, lần thứ 3 rút tờ mệnh giá **3** đồng) và cách rút **(1, 3, 2)** là hai cách khác nhau.

**Input**:
- Dòng đầu gồm 2 số nguyên **n** và **m (0 < n ≤ 10; 0 < m < 1000)**
- N dòng tiếp theo, dòng thứ **i** là số nguyên dương **a[i] < m.**

**Output**: ghi số nguyên dương **k** là số lượng cách rút.

**Ví dụ**:

| Input | Output |
|---|---|
| 4 6<br>1<br>2<br>3<br>4 | 8 |

**Giải**

https://youtu.be/qwW03xjj5XI

Ta rút lần lượt mỗi lần 1 tờ tiền bất kỳ trong các tờ tiền, giả sử sau k lần (được k tờ) sẽ được số tiền ≥ m thì ta không rút nữa
- Nghiệm: x[1..] với x[i] là chỉ số của tờ tiền mà được rút trong lần i
- Tập khả năng x[i] = j: j ∈ {1, 2, …, n} và free[j] = true, tức tờ j chưa được rút trước đó.
- Điều kiện dừng: tổng số tiền các tờ đã rút ≥ m.

Cài đặt

| Pascal | C++ |
|---|---|
| <pre>procedure vet(i:longint);<br>   for j:=1 to n do<br>      if free[j]=true then<br>         x[i]:=j;<br>         free[j]:=false;<br>         s:=s+a[j];<br>         if s>=m then<br>            if s=m then<br>               inc(res);<br>         else<br>            vet (i+1);<br>         free[j]:=true;<br>         s:=s-a[j];</pre> | <pre>void vet(int i)<br>   for(int j=1;j<=n;j++)<br>     if(free[j]==true)<br>       x[i]=j;<br>       free[j]=false;<br>       s=s+a[j];<br>       if(s>=m)<br>         if(s==m)<br>           res++;<br>       else<br>         vet(i+1);<br>       free[j]=false;<br>       s=s-a[j];</pre> |

**code c mau**

```cpp
#include<bits/stdc++.h>
using namespace std;
int n,m,s=0, d=0;
int a[100], x[100]={0};
bool check[100]={true};
void nhap()
{
    cin>>n>>m;
    for(int i=1;i<=n;i++) cin>>a[i];
}
void xuat(int i)
{
    for(int j=1;j<=i;j++)
        cout<<x[j]<<" ";
    cout<<endl;
}
void vet(int i)
{
    for(int j=1;j<=n;j++)
    {
        if(check[j]==true)
        {
            x[i]=j;
            s=s+a[j];
            check[j]=false;
            if(s>=m)
            {
                if(s==m)
                {
                    //xuat(i);
                    d++;
                }
            }
            else vet(i+1);
            s=s-a[j];
            check[j]=true;
        }
    }
}
int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    freopen("RUTTIEN4.inp","r",stdin);
    freopen("RUTTIEN4.out","w",stdout);
    nhap();
    for(int i=1;i<=n;i++) check[i]=true;
    vet(1);
    cout<<d;
}
```

### Bài 59. RUTTIEN5 – Xếp quân hậu

*(Bản gốc chỉ có tên bài, chưa có nội dung.)*

## 3. Chia để trị, tính lũy thừa nhanh

### Bài 60. POWER – Tính lũy thừa

Cho hai số nguyên không âm A và N (A, N ≤ 10¹⁸ và A + N > 0), hãy tính *A^N*.

**Input**:
- Dòng đầu là số nguyên T (T ≤ 10) là số lượng test trong file
- T dòng tiếp theo mỗi dòng gồm 2 số A và N

**Output**: Gồm T dòng, mỗi dòng là kết quả của *A^N* sau khi mod cho (10⁹+9).

**Giới hạn**: 20% điểm có n ≤ 10⁵.

| Input | Output |
|---|---|
| 3<br>3 2<br>9 8<br>1 1000000000 | 9<br>43046721<br>1 |

**Giải**

2. Nghe giảng: https://youtu.be/k_K21UT9W3c

<u>**Cách đơn giản: aⁿ = a\*a\*a…a**</u>

```pascal
function luythua(a,n:int64):int64
     s:=1;
     for i:=1 to n do s:=s*a;
     exit(s);
```

Độ phức tạp O(N). Để tính aⁿ ta cần n phép tính.

<u>**Chia để trị:**</u>

Tư tưởng của chiến lược chia để trị như sau: Lập công thức tính kết quả bài toán dựa theo bài toán con (cũng bài toán ấy nhưng kích thước nhỏ hơn). Công thức này còn gọi là công thức truy hồi.

ví dụ: aⁿ = a^(n−1) \* a nếu n > 0; aⁿ = 1 nếu n = 0

```
a^5 = a^4                    * a
      (a^3              * a) * a
      ((a^2        * a) * a) * a
      (((a^1  * a) * a) * a) * a
      ((((a^0*a) *a * a) *a) * a
      ((((1*a) *a * a) *a) * a
```

Với các bài toán lập được công thức truy hồi, ta có thể cài đặt <u>**đệ quy**</u> như sau:

```pascal
function luythua(a,n:int64):int64;
     if n = 0 then exit(1)
     else
          s:= luythua(a,n-1)*a;
          exit(s);
```

Với công thức truy hồi trên để tính a¹⁰, hàm ***luythua*** sẽ gọi lại chính nó với các tham số nhỏ hơn

*luythua(a,10) → luythua(a,9) → ... → luythua(a,1) → luythua(a,0)*

ta phải thực hiện n lần gọi hàm lồng nhau, chi phí cũng như cách trên.

<u>**Chia để trị**</u>

Ta xét 1 công thức truy hồi khác cho bài toán trên

```
a^n = a^(n div 2) * a^(n div 2)        nếu n chẵn
      a^(n div 2) * a^(n div 2) * a    nếu n lẻ
      1                                nếu n = 0
```

```cpp
long long lt(long long a, long long n) {
    if (n == 0) return 1;
    long long t = lt(a, n/2);
    t = t * t;
    if (n % 2 == 0) return t;
    return (t * a);
}
```

Với công thức truy hồi trên để tính a¹⁰, hàm luythua sẽ gọi lại chính như sau:

*luythua(a,10) → luythua(a,5) → luythua(a,2) → luythua(a,1) → luythua(a,0)*

Số lần gọi hàm sẽ ít hơn rất nhiều so với cách trên. Việc "chia" bài toán ra còn phân nửa như trên gọi nôm na là ***"chặt nhị phân"***

<u>**Mod 10⁹+9**</u>

```pascal
hs:=1000000009;
function luythua(a,n:int64):int64;
     if n = 0 then exit(1)
     tmp:=luythua(a,n div 2);
     tmp:=(tmp*tmp) mod hs;
     if n mod 2 = 0 then exit(tmp)
     else exit((tmp*(a mod hs)) mod hs);
```

**code c++**

https://ideone.com/4L66p9

```cpp
#include <bits/stdc++.h>
using namespace std;
long long t,a,n,s,m=1000000009;

long long lt(long long a, long long n) {
    if (n == 0) return 1;
    long long t = lt(a, n/2);
    t = ((t % m) * (t % m)) % m;
    if (n % 2 == 0) return t;
    return ((t % m) * (a % m)) % m;
}

int main()
{
   freopen("POWER.inp","r",stdin);
   freopen("POWER.out","w",stdout);
   scanf("%lld",&t);
   for(int i = 1; i <= t ; i++)
   {
       scanf("%lld%lld",&a,&n);
       s=lt(a,n);
       printf("%lld\n",s);
   }
}
```
