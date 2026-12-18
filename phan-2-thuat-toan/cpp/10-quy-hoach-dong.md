# X. QUY HOẠCH ĐỘNG

> Bản gốc: [thuat_toan_NQV.pdf – trang 78](../thuat_toan_NQV.pdf#page=81)

## 1. quy hoạch động (dp) – bậc thang (k2.4 k3.4 k5.1 k6.3)

### Bài 49. BACTHANG1 – Bậc thang 1 (t9d6)

Bờm chơi trò chơi điện tử Lucky Luke đến màn phải điều khiển Lucky leo lên một cầu thang gồm **n** bậc.Các bậc thang được đánh số từ **1** đến **n** từ dưới lên trên. Lucky có thể đi lên một bậc thang, hoặc nhảy một bước lên hai bậc thang. Biết ban đầu, Lucky đứng ở bậc thang số **1**.

Chơi đến đây, Bờm chợt nảy ra câu hỏi: có bao nhiêu cách để Lucky leo hết được cầu thang? (nghĩa là leo đến bậc thang thứ **n**). Bờm muốn nhờ bạn trả lời câu hỏi này.

**Input:** gồm số nguyên **n** là số bậc của cầu thang **(2 ≤ n ≤ 50).**

**Ouput**: số cách leo lên bậc thứ **n**.

| Input | Output |
|---|---|
| 3 | 2 |

**giải**

n! = 1 \* 2 \* … \* (n – 1) \* n

cài trực tiếp

```cpp
s = 1;
for(int i=1; i <= n;i++) s = s * i;
```

công thức truy hồi

```
n!   = (n – 1)! * n      nếu n > 1
     = 1                 nếu n = 1 (cơ sở)
5!   = 4! * 5
     = (3! * 4) * 5
     = ((2! * 3) * 4) * 5
     = (((1! * 2) * 3) * 4) * 5)
     = ((((1) * 2) * 3) * 4) * 5)
```

gọi f[i] = i!, output = f[n]

```cpp
f[1] = 1;
for(int i=2;i<=n;i++)
     f[i] = f[i-1] * i;
```

https://youtu.be/1jr1JxNPEUo

**Phương pháp chia để trị:** lập công thức tính kết quả bài toán lớn từ chính kết quả của các bài toán con kích thước nhỏ hơn (công thức truy hồi, đệ quy)

vd:

n! = 1 \* 2 \* … \* (n – 1) \* n

```
n!   = (n – 1)! * n      nếu n > 1
     = 1                 nếu n = 1
5!   = 4! * 5
     = (3! * 4) * 5
     = (2! * 3) * 4 * 5
     = (1! * 2) *3 * 4 * 5
     = 1 * 2 * 3 * 4 * 5
```

xʸ = x \* x \* … \* x (y thừa số x)

```
x^y  = x^(y/2) * x^(y/2)        (nếu y chẵn, y > 0)
     = x^(y/2) * x^(y/2) * x    (nếu y lẻ)
     = 1                        nếu y = 0
```

**Quy hoạch động**: phương án lưu lại kết quả các bài toán con để tính ra kết quả bài toán lớn.

Gọi f[i] là số cách leo lên bậc thang thứ i. output = f[n]

Các cách leo lên bậc ***i*** sẽ thuộc 1 trong 2 loại:

![cầu thang](../hinh/bacthang.png)

- Luke leo lên bậc i-1 và bước thêm một bước. có f[i – 1] cách
- Luke leo lên bậc i-2 và nhảy thêm hai bước, có f[i – 2] cách

Vậy f[i] = f[i – 1] + f[i – 2]

Bài toán cơ sở:

f[2] = 1, bước 1 bước từ bậc 1 lên bậc 2

f[3] = 2, &nbsp;&nbsp;&nbsp;cách 1: bước 1 lần 2 bước,

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;cách 2: bước 2 lần 1 bước

```cpp
f[2]=1;f[3]=2;
for(int i=4;i<=n;i++)
     f[i]=f[i-1]+f[i-2];
```

**code c mau**

```cpp
#include <bits/stdc++.h>
using namespace std;
int n;
long long f[55];

void giai(){
    f[2]=1;f[3]=2;
    for(int i=4;i<=n;i++)
        f[i]=f[i-1]+f[i-2];
    cout<<f[n];
}

int main(){
    freopen("bacthang1.inp", "r", stdin);
    freopen("bacthang1.out", "w", stdout);
    cin>>n;
    giai();
}
```

**code pascal mau**

```pascal
var n:longint;
    f:array[0..55] of int64;

Procedure giai;
var i:longint;
begin
    f[2]:=1;f[3]:=2;
    for i:=4 to n do
         f[i]:=f[i-1]+f[i-2];
    write(f[n]);
end;

begin
    assign(input,'bacthang1.inp'); reset(input);
    assign(output,'bacthang1.out'); rewrite(output);
    read(n);
    giai;
end.
```

## 2. dp - dãy con tăng dài nhất (t7d2 t7d6)

### Bài 50. LIQLIS – Dãy con tăng dài nhất

Cho dãy **a₁, a₂, .., aₙ** có **n** phần tử. Dãy con của dãy **a** được tạo thành bằng các xóa một số phần tử trong dãy **a** và vẫn giữ nguyên các vị trí còn lại.

Ví dụ cho dãy a: **2 4 6 1 7**
- Dãy **2 1 7** là một dãy con của **a** (xóa **4 6**)
- Dãy **2 4 1** là một dãy con của **a** (xóa **6 7**)
- Dãy **4 2** không phải là một dãy con của **a**.

**Yêu cầu**: Hãy tìm một dãy con tăng có nhiều phần tử nhất của dãy.

**Input**:
- Dòng đầu là số nguyên dương **n (n ≤ 10⁵)**
- Dòng sau gồm **N** số, mỗi số là một số nguyên **aᵢ** của dãy **(|aᵢ| ≤10⁹)**

**Output**
- Dòng đầu ghi số lượng phần tử của dãy con
- Dòng sau ghi chỉ số các phần tử thuộc dãy con.

**Subtask**:
- Sub 1: 40 test từ 1 - 40 = 40 điểm có 50% test có **n ≤ 20;**
- Sub 2: 3 test từ 41 - 43 = 30 điểm có **n ≤ 10³;**
- Sub 3: 3 test từ 44 - 46 = 30 điểm có **n ≤ 10⁵.**

**Ví dụ:**

| Input | Output |
|---|---|
| 10<br>5 <u>**2 3 4**</u> 9 10 <u>**5 6 7**</u> 3 | 6<br>2 3 4 7 8 9 |

**Giải – DAYCON spoj**

**Vét (sub 1)**

x[1..k]: x[i] = j, a[j] phần tử thứ i trong dãy con thỏa đề tìm được.

x[i] = j, x[i - 1] ≤ j ≤ n, a[j] ≥ a[x[i-1]]

**dp (sub 2)**

video liqlis sub2 https://youtu.be/CkeSzADRBr8

<u>**Thuật toán**</u>

**Hàm mục tiêu**: Theo cách nghĩ thông thường

f[i] = độ dài dãy con thỏa đề của dãy các phần tử a[1], a[2], …, a[i]. Output f[n].

→ khó lập công thức truy hồi.

f[i] = độ dài dãy con thỏa đề của dãy các phần tử a[1], a[2], …, a[i] và <u>**có phần tử cuối là a[i]**</u>.

Ví dụ:

5 <u>**2 3 4**</u> 9 10 <u>**5**</u> 6 7 3

f[7] = 4.

Output = max(f[1],f[2], …,f[n])

**Công thức truy hồi**

Dãy con f[i] được xây dựng bằng cách nối thêm phần tử a[i] vào một trong các dãy con f[j] trước đó (j =1 .. i – 1) và a[i] > a[j] . Để dãy con này là dài nhất có thể thì

```
f[i] = max(f[j], j=1..i-1, a[j] < a[i]) + 1;     nếu tồn tại a[j]<a[i]
     = 1      nếu không có a[j]<a[i];     //dãy có chỉ có 1 phần tử a[i]
```

**Cơ sở: f[1] = 1;**

Viết thủ tục **giai**, để tính mảng f[] theo chiến lược quy hoạch động

```cpp
void giai()
    f[1]=1;f[0]=0;
    for(int i=2;i<=n;i++)
        jmax=0;
        for(int j=1;j<=i-1;j++)
            if(a[j]<a[i]&&f[j]>f[jmax])
                jmax=j;
        f[i]=f[jmax]+1;
        t[i]=jmax;// a[jmax]  a[i]
    imax=1;
    for(int i=2;i<=n;i++)
        if(f[i]>f[imax]) imax=i;
    cout<<f[imax]<<endl;
    truyvet(imax);
```

<u>**Cài đặt**</u>

Viết thủ tục **truyvet** để xuất các phần tử trong dãy con tìm được, trong thủ tục **giai** bên dưới, ta dùng mảng t[] để lưu vết, với t[i] = j nghĩa là phần tử a[i] sẽ được nối thêm vào sau phần tử a[j] trước đó.

```cpp
void truyvet(int k)
    int d=0;
    while(k>0)
        d++;
        ds[d]=k;
        k=t[k];
    for(int i=d;i>=1;i--)
        cout<<ds[i]<<" ";
```

**code c mau (sub 2)**

```cpp
#include <bits/stdc++.h>
using namespace std;
int n,a[100001],f[100001],b[100001],res=0,maxx=1;
int t[1000005];
int ds[1000005];

void nhap()
{
    cin>>n;
    for(int i=1;i<=n;i++)
        cin>>a[i];
}

void truyvet(int k)
{
    int d=0;
    while(k>0)
    {
        //cout<<k<<" ";
        d++;
        ds[d]=k;
        k=t[k];
    }
    for(int i=d;i>=1;i--)
        cout<<ds[i]<<" ";
}

void giai()
{
    int jmax,imax;
    f[1]=1;f[0]=0;
    for(int i=2;i<=n;i++)
    {
        jmax=0;
        for(int j=1;j<=i-1;j++)
            if(a[j]<a[i]&&f[j]>f[jmax])
                jmax=j;
        f[i]=f[jmax]+1;
        t[i]=jmax;
    }
    imax=1;
    for(int i=2;i<=n;i++)
        if(f[i]>f[imax]) imax=i;
    cout<<f[imax]<<endl;
    truyvet(imax);
}


int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    freopen("liqlis.inp","r",stdin);
    freopen("liqlis.out","w",stdout);
    nhap();
    giai();
}
```

**giải, sub3, N ≤ 10⁵.**

video liqlis sub 3 https://youtu.be/v84USQlBeSM

Thuật toán của chúng ta hiện tại có chi phí O(n²) do để tính mỗi f[i], ta phải tìm dãy con tốt nhất trong các dãy đã có (f[1], f[2], …, f[i-1]) để nối a[i] vào mất O(N)

```cpp
    f[1]=1;f[0]=0;
    for(int i=2;i<=n;i++){
        jmax=0;
        for(int j=1;j<=i-1;j++)
            if(a[j]<a[i]&&f[j]>f[jmax])
                jmax=j;
        f[i]=f[jmax]+1;
        t[i]=jmax;
    }
```

Để chạy được với n = 10⁵, ta phải cải tiến tìm ***jmax*** trong **log(N)**.

Xét ví dụ sau:

Ý tưởng như sau:

```
a[]      5    2    4    3    8    12    5    11    10    3
f[]      1    1    2    2    3     4    3     4
-------------------------------------------------------------
Chỉ số   1    2    3    4    5     6    7     8     9    10
```

Để tính f[9] (có a[9] = 10), ta có 2 phương án tối ưu là nối a[9] vào sau a[5] hoặc vào sau a[7] đều có độ dài là 3. Ta nhận thấy, để tính f[9] thì việc lưu lại f[5] là thừa thãi (vì đã có f[7] cũng dài 3 nhưng a[7] lại nhỏ hơn nên dễ nối a[9] vào sau hơn). **Ta nghĩ đến việc, với mỗi độ dài, chỉ cần lưu lại 1 dãy con tốt nhất (có phần tử cuối cùng nhỏ nhất).**

Tạo mảng b[], với b[i] = chỉ số phần tử cuối cùng của <u>dãy con độ dài i</u>. với mỗi dãy con, ta luôn chọn phần tử cuối cùng có giá trị nhỏ nhất. Ví dụ b[3] = 7

![mảng b](../hinh/liqlis-b.png)

Ta sẽ cập nhật mảng b[] cùng với việc tính mảng f[],

khi tính f[i], ta sẽ tìm trên mảng b[] phần tử thứ k lớn nhất và a[b[k]] < a[i]. Để ý a[b[1]], a[b[2]], … là 1 dãy tăng dần nên có thể áp dụng tìm kiếm nhị phân.

Khi đó jmax=b[k].

**cài đặt**

```cpp
int bs(int x,int l,int r){
    int res=0,m;
    while(l<=r)
        m=(l+r)/2;
        if(a[b[m]]<x)
            res=m;
            l=m+1;
        else r=m-1;
    return b[res];

void giai()
    int res,jmax;
    f[1]=1;res=1;b[1]=1;
    for(int i=2;i<=n;i++)
        jmax=bs(a[i],1,f[res]);
        f[i]=f[jmax]+1;
        t[i]=jmax;
        b[f[i]]=i;
        if(f[i]>f[res]) res=i;
    cout<<f[res]<<endl;
    truyvet(res);
}
```

**code c mau, sub 3**

```cpp
#include <bits/stdc++.h>
using namespace std;
int n,a[100001],f[100001],b[100001],res=0,maxx=1;
int t[1000005];

void nhap()
{
    cin>>n;
    for(int i=1;i<=n;i++)
        cin>>a[i];
}

int ds[1000005];
void truyvet(int k)
{
    int d=0;
    while(k>0)
    {
        //cout<<k<<" ";
        d++;
        ds[d]=k;
        k=t[k];
    }
    for(int i=d;i>=1;i--)
        cout<<ds[i]<<" ";
}

int bs(int x,int l,int r)
{
    int res=0,m;
    while(l<=r)
    {
        m=(l+r)/2;
        if(a[b[m]]<x)
        {
            res=m;
            l=m+1;
        }
        else r=m-1;
    }
    return b[res];
}

void giai()
{
    int res,jmax;
    f[1]=1;res=1;b[1]=1;
    for(int i=2;i<=n;i++)               n.log(n) n ≤2.10^5   n ≤ 20
    {
        jmax=bs(a[i],1,f[res]);
        f[i]=f[jmax]+1;
        t[i]=jmax;
        b[f[i]]=i;
        if(f[i]>f[res]) res=i;
    }
    cout<<f[res]<<endl;
    truyvet(res);
}

void xuat()
{
    res=maxx;
    for (int i=n;i>=1;i--){
        if (res==f[i]){
            a[res]=i;
            res--;
        }
        if (res==0) break;
    }
    cout<<maxx<<endl;
    for (int i=1;i<=maxx;i++) cout<<a[i]<<" ";
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    freopen("liqlis.inp","r",stdin);
    freopen("liqlis.out","w",stdout);
    nhap();
    giai();
}
```

> *Ghi chú khi chép lại:* dòng `for(int i=2;i<=n;i++)` trong `giai()` ở bản gốc có kèm ghi chú `n.log(n) n ≤2.10^5 n ≤ 20` ngay trên dòng code (giữ nguyên ở trên; khi chạy cần xóa phần ghi chú này).

## 3. Dp – nhiều mảng (t10d4 t9d5)

### Bài 51. LINEGAME – Trò chơi với băng số

Trò chơi với băng số là trò chơi tham gia trúng thưởng được mô tả như sau: Có một băng hình chữ nhật được chia ra làm **n** ô vuông, đánh số từ trái qua phải bắt đầu từ **1**. Trên ô vuông thứ **i** người ta ghi một số nguyên dương **aᵢ, i = 1, 2, ..., n**. Ở một lượt chơi, người tham gia trò chơi được quyền lựa chọn một số lượng tùy ý các ô trên băng số. Giả sử theo thứ tự từ trái qua phải, người chơi lựa chọn các ô **i₁, i₂, ..., iₖ**. Khi đó điểm số mà người chơi đạt được sẽ là: **ai₁ - ai₂ + ai₃ – ai₄ + ... + (-1)^(k-1) aiₖ**

**Yêu cầu:** Hãy tính số điểm lớn nhất có thể đạt được từ một lượt chơi.

**Input**
- Dòng đầu tiên chứa số nguyên dương **n (n ≤ 10⁶)** là số lượng ô của băng số;
- Dòng thứ hai chứa n số nguyên dương **a₁, a₂, ..., aₙ (aᵢ ≤ 10⁴, i = 1, 2, ..., n)** ghi trên băng số. Các số liên tiếp trên cùng dòng được ghi cách nhau bởi ít nhất một dấu cách.

**Output:** Một số nguyên duy nhất là số điểm lớn nhất có thể đạt được từ một lượt chơi.

**Ràng buộc:** 60% số test ứng với 60% số điểm của bài có **1 ≤ n ≤ 20.**

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 7<br>4 9 2 4 1 3 7 | 17 | ![Những ô được chọn](../hinh/linegame.png) |

**giải**

2. Nghe giảng: https://youtu.be/EPJkIDU81Yw

- Gọi f[i] là tổng lớn nhất khi giải bài toán từ a₁, a₂, … aᵢ sao cho số hạng cuối cùng của dãy con được chọn mang dấu + phía trước
- g[i] tổng lớn nhất khi giải bài toán từ a₁, a₂, …, aᵢ₋₁, aᵢ sao cho số hạng cuối cùng mang dấu –

output = max(f[n],g[n])
- f[0]:=0;g[0]:=0;
- f[i] = max(f[i-1], g[i-1] + a[i])
- g[i] = max(g[i-1], f[i-1] – a[i])

**code c++**

```cpp
#include<bits/stdc++.h>
using namespace std;
int n,a[1000005];
long long f[1000005],g[1000005],s;

void giai(){
     f[0]=0;g[0]=0;
     for(int i=1;i<=n;i++){
          f[i]=max(f[i-1],g[i-1]+a[i]);
          g[i]=max(g[i-1],f[i-1]-a[i]);
     }
     s=max(f[n],g[n]);
     cout<<s;
}

int main(){
     cin>>n;
     for(int i=1;i<=n;i++) cin>>a[i];
     giai();
}
```

## 4. dp cái túi (t11d4 2.7)

### Bài 52. BBAG – Cái túi

![cái túi](../hinh/bbag-tui.png)

Trong siêu thị có **n** đồ vật, vật thứ **i** có trọng lượng **w[i]** và giá trị **v[i].** Một tên trộm đột nhập vào siêu thị, tên trộm mang theo một cái túi có thể mang được trọng lượng tối đa **m**.

**Yêu cầu**: cho biết tên trộm sẽ lấy đi những gói hàng nào để được tổng giá trị lớn nhất.

**Input**
- Dòng 1 chứa 2 số **n, m (n ≤ 2000, m ≤ 2000).**
- **n** dòng tiếp theo, dòng thứ **i** chứa 2 số nguyên dương **w[i], v[i] (w[i], v[i] ≤ 1000)**

**Output**
- Ghi giá trị lớn nhất tên trộm có thể lấy
- Dòng thứ hai ghi số lượng gói hàng lấy được **k.**
- Dòng thứ ba ghi **k** số là chỉ số những gói bị lấy.

**Giới hạn**: 75% test có m < 1000.

**Ví dụ:**

| Input | Output |
|---|---|
| 5 11<br>3 3<br>3 4<br>5 4<br>9 10<br>4 5 | 12<br>3<br>1 2 5 |

**giải**

**f[i][j]** = tổng giá trị lớn nhất của túi khi xét từ vật **1** đến vật **i** và tổng khối lượng chưa vượt quá **j.**

**Output** = f[n][m]

**Tính f[i][j]** : vật đang xét là vật có trọng lượng **wᵢ**, với trọng lượng của túi không được quá **j**. Có 2 khả năng xảy ra :

\* Nếu chọn vật **i** đưa vào túi, trọng lượng túi trước đó phải **≤ j-w[i].** Tổng giá trị lớn nhất của túi lúc này là **f[i][j] = f[i-1][j-w[i]) + v[i]**

\* Nếu không chọn **wᵢ**, trọng lượng của túi là như cũ (trước khi chọn wᵢ): **f[i][j] = f[i-1][j].**

**f[i][j]=max(f[i-1][j-w[i]] + v[i], f[i-1][j])**

**Cơ sở**

Dễ thấy **f[0][j]** là giá trị lớn nhất có thể có bằng cách xét 0 gói → **f[0][j] = 0**

![bảng f](../hinh/bbag-bang.png)

**Truy vết**

1. Nếu **f[n][m] = f[n-1][m]** thì tức là không chọn gói thứ **n**, ta truy tiếp **f[n – 1][m]**
2. Nếu **f[n][m] <> f[n-1][m]** thì tức là có chọn gói thứ **n** và truy tiếp **f[n-1][m – w[n]].**

Cứ tiếp tục cho tới khi truy lên tới hàng 0.

![truy vết trên bảng f](../hinh/bbag-truyvet.png)

**code c mau**

https://ideone.com/AKDSKr

```cpp
#include <bits/stdc++.h>
#define task "bbag"
using namespace std;

int n,m,w[2001],v[2001],f[2001][2001];
vector<int> ans;

void nhap(){
     cin >> n >> m;
    for(int i = 1;i <= n;++i)cin>>w[i]>>v[i];
}


void truy(int n,int m){
    int res[5000],d=0;
    while(f[n][m]>0){
        if(f[n-1][m]!=f[n][m]){
            d++;res[d]=n;
            m=m-w[n];
        }
        n--;
    }
    cout<<d<<endl;
    for(int i=1;i<=d;i++) cout<<res[i]<<" ";
}

void xuly(){
    for(int i=0;i<=m;i++) f[0][i] = 0;
    for(int i = 1;i <= n;++i){
        for(int j = 1;j <= m;++j){
            if(j>=w[i]) f[i][j]=max(f[i-1][j],f[i-1][j-w[i]]+v[i]);
            else f[i][j]=f[i-1][j];
        }
    }
    cout<<f[n][m]<<endl;
    truy(n,m);
}

int main(){
     ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
     freopen(task".inp","r",stdin);
    freopen(task".out","w",stdout);
     nhap();
     xuly();
}
```

## 5. dp-xâu con chung (k5.5)

### Bài 53. QBSTR – Xâu con chung dài nhất

Xâu ký tự **X** được gọi là xâu con của xâu ký tự **Y** nếu ta có thể xoá đi một số ký tự trong xâu **Y** để được xâu **X.**

Cho biết hai xâu ký tự **A** và **B** <u>**ít hơn 255**</u> kí tự, hãy tìm xâu ký tự **C** có độ dài lớn nhất và là con của cả **A** và **B.**

**Input**
- Dòng 1: chứa xâu **A**
- Dòng 2: chứa xâu **B**

**Output:**
- Dòng một ghi độ dài xâu **C** tìm được.
- Dòng hai ghi xâu **C**

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| abc1def2ghabci3<br>abcdefghi123 | 10<br>abcdefghi3 | **abc**1**def**2**gh**abc**i3**<br>**abcdefghi**12**3** |

**Giải XAUCHUNG SPOJ**

https://youtu.be/j8v_qX5i-AU

<u>**Thuật toán**</u>

Gọi f[i][j] là độ dài xâu con chung dài nhất của xâu A(i) gồm i kí tự đầu của Avà xâu B(j) gồm j kí tự đầu của B. Ví dụ:

A = <u>a **d c** e **f** g a</u> b c

B = <u>**d c** h **f** k</u> b

f[7][5] = 3

Output = f[m][n], với m là độ dài của xâu A, n là độ dài của xâu B

**Công thức truy hồi**

**f[i][j] = f[i-1][j-1] + 1 nếu x[i] = y[j]**

Ví dụ: f[8][6] = f[7][5] + 1 (do x[8] = y[6] nên nối thêm 1 kí tự vào sau xâu con chung trước đó)

**f[i][j] = max(f[i-1][j], f[i][j-1]) nếu x[i] <>y[j]**

Ví dụ: f[7][4] = max(f[6][4], f[7][3]) = 3

A = <u>a **d c** e **f** g a</u> b c

B = <u>**d c** h **f**</u> k b

**Cơ sở:** f[0][j] = f[i][0] = 0. (i = 0...m, j=0...n, m, n lần lượt là độ dài của A và B)

**truy vết**

ví dụ:

X='abc1d'

Y='aebfcgd'

![truy vết bảng f](../hinh/qbstr-truyvet.png)

**code c mau**

```cpp
#include<bits/stdc++.h>
using namespace std;

string x,y;
int f[1000][1000],m,n;

void nhap(){
    getline(cin,x);
    getline(cin,y);
}

void truy_vet(){
    string k="";
    int res=f[m][n];
    int i=m,j=n;
    while(res!=0){
        if(x[i]==y[j]){
            k=x[i]+k;
            res=res-1;
            i--;j--;
        }
        else{
            if(f[i-1][j]==res) i=i-1;
            else j=j-1;
        }
    }
    cout<<k;
}
void xuli(){
    m=x.length();n=y.length();
    x=' '+x;
    y=' '+y;
    for(int i=1;i<=m;i++){
        for(int j=1;j<=n;j++){
            if(x[i]==y[j]){
                f[i][j]=f[i-1][j-1]+1;
            }
            else{
                f[i][j]=max(f[i-1][j],f[i][j-1]);
            }
        }
    }
    cout<<f[m][n]<<endl;
    truy_vet();

}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    freopen("qbstr.inp","r",stdin);
    freopen("qbstr.out","w",stdout);
    nhap();
    xuli();
}
```

## 6. Dp xâu đối xứng

### Bài 54. NKPALIN – Xâu con đối xứng

Một chuỗi được gọi là đối xứng (palindrome) nếu như khi đọc chuỗi này từ phải sang trái cũng thu được chuỗi ban đầu.

**Yêu cầu**: tìm một chuỗi con đối xứng dài nhất của một chuỗi **s** cho trước. Chuỗi con là chuỗi thu được khi xóa đi một số ký tự từ chuỗi ban đầu.

**Input**: Gồm một dòng duy nhất chứa chuỗi **s**, chỉ gồm những chữ cái in thường.

**Output**: Gồm một dòng duy nhất là một xâu con đối xứng dài nhất của xâu **s**. Nếu có nhiều kết quả, chỉ cần in ra một kết quả bất kỳ.

**Giới hạn**: Chuỗi **s** có độ dài không vượt quá **2000**.

**Ví dụ:**

| Input | Output |
|---|---|
| lmevxeyzl | level |

**Giải dp, DOIXUNG**

Gọi f[i][j] là độ dài xâu con đối xứng dài nhất của đoạn s[i...j]. Output = f[1][ n]
- f[i][j] = f[i+1][j-1] + 2 nếu s[i] = s[j] &nbsp;&nbsp;&nbsp;&nbsp; lm**e**<u>vx</u>**e**yzl &nbsp;&nbsp; f[3][6]=f[4][5]+2
- f[i][ j] = max( f[i+1][j], f[i][j-1]) +1][ nếu s[i] <> s[j] &nbsp;&nbsp;&nbsp;&nbsp; l<u>**mevxe**</u>yzl &nbsp;&nbsp; l<u>**mevxey**</u>zl

**Cơ sở**: f[i][i] = 1

Chú ý thứ tự tính bảng f. Ta tính từ hàng (n-1) về hàng 1, cột từ trái qua phải (i+1) đến n.

![thứ tự tính bảng f](../hinh/nkpalin-thutu.png)

**truy vết**
- f[i][j] = f[i+1][j-1] + 2 nếu s[i] = s[j]
- f[i][ j] = max(f[i+1][j], f[i][j-1]) nếu s[i] <> s[j]

![truy vết bảng f, f[1][9] = 5](../hinh/nkpalin-truyvet.png)

**code c mau**

```cpp
#include <bits/stdc++.h>
using namespace std;
int n,f[2005][2005];
string s;

void truyvet(){
    string res="";
    int i=1,j=n;
    while(i<=n&&j>=i)
        if(s[i]==s[j]){
            res=res+s[i];
            i++;j--;
        }
        else
            if(f[i][j]==f[i+1][j]) i++;
            else j--;
    cout<<res;
    int k;
    if(f[1][n]%2==0) k=res.size()-1;
    else k=res.size()-2;
    for(int i=k;i>=0;i--) cout<<res[i];
}

void giai(){
    for(int i=1;i<=n;i++) f[i][i]=1;
    for(int i=n-1;i>=1;i--)
        for(int j=i+1;j<=n;j++)
            if(s[i]==s[j]) f[i][j]=f[i+1][j-1]+2;
            else f[i][j]=max(f[i+1][j],f[i][j-1]);
    truyvet();
}

int main (){
    cin>>s;n=s.size();s=' '+s;
    giai();
}
```
