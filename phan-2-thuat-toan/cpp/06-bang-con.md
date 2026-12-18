# VI. BẢNG CON

> Bản gốc: [thuat_toan_NQV.pdf – trang 42](../thuat_toan_NQV.pdf#page=45)

## 1. Tổng bảng con

### Bài 28. TONGBANGCON – Tính tổng bảng con

Cho bảng A gồm **m x n** số nguyên và **k** truy vấn. Mỗi truy vấn dạng **x[1] y[1] x[2] y[2] (x[1] ≤ x[2]; y[1] ≤ y[2]).**

**Yêu cầu**: với mỗi truy vấn, hãy tính tổng các số nguyên trong bảng con có góc trái trên là **x[1] y[1]** và góc phải dưới là **x[2] y[2].**

**Input**
- Dòng đầu ghi 2 số nguyên dương **m n. (1 ≤ m, n ≤ 1000)**
- **m** dòng sau, mỗi dòng ghi **n** số nguyên của bảng **a. (a[i] ≤ 10¹²)**
- Dòng tiếp theo ghi số nguyên dương **k (1 ≤ k ≤ 10⁵)**
- k dòng tiếp theo, mỗi dòng ghi bốn số nguyên **x[1] y[1] x[2] y[2] (1 ≤ x[1] ≤ x[2] ≤ m; 1 ≤ y[1] ≤ y[2] ≤ n)**

**Output:** xuất **k** dòng, mỗi dòng là đáp án của một truy vấn.

**Giới hạn:**
- 75% test có **m, n, k ≤ 500**
- 25% test không có ràng buộc thêm

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 4 6<br>1 9 1 1 4 1<br>9 9 9 9 3 2<br>1 9 9 9 2 3<br>1 9 9 1 1 4<br>3<br>1 1 2 2<br>2 1 3 4<br>3 5 4 5 | 28<br>64<br>3 | 3 bảng con cần tính tổng như sau:<br>![3 bảng con](../hinh/tongbangcon-vidu.png) |

**giải**

https://youtu.be/4fWYg3rpBUk

**subtask 1**

```cpp
long long tong(int x1, int y1, int x2, int y2){
     long long s = 0;
     for(int i = x1; i <= x2; i++)
          for(int j = y1; j <= y2; j++)
               s = s + a[i][j];
     return s;
}
void giai()
{
    int k,x1,y1,x2,y2;
    long long res;
    cout<<k<<endl;
    for(int i=1;i<=k;i++){
            cin>>x1>>y1>>x2>>y2;
            res=tinhtong(x1,y1,x2,y2);
            cout<<res<<endl;
       }
}
```

**subtask 2**

tạo trước mảng f[][] với f[i][j] = tổng bảng con có góc trái trên (1, 1) và góc phải dưới (i, j)

```cpp
void tinhf(){
    for(int i=1;i<=m;i++){
         for(int j=1;j<=n;j++){
           f[i][j]=f[i-1][j]+f[i][j-1]-f[i-1][j-1]+a[i][j];
        }
    }
}
```

![Ví dụ tính f[3,5] và tong(2,3,3,5)](../hinh/tongbangcon-f.png)

```cpp
int tong(int x1, int y1, int x2, int y2){
     s = f[x2][y2] - f[x1-1][y2] - f[x2][y1-1] + f[x1-1][y1-1];
     return s;
}
```

**code c++**

```cpp
#include <bits/stdc++.h>
using namespace std;
int m,n;
long long  a[1002][1002],s;
//int x1,x2,y1,y2;
long long f[1002][1002];

void nhap(){
    cin>>m>>n;
    for(int i=1;i<=m;i++)
        for(int j=1;j<=n;j++) cin>>a[i][j];
}
void tinhf(){
    for(int i=0;i<=m;i++) f[i][0]=0;
    for(int j=0;j<=n;j++) f[0][j]=0;
    for(int i=1;i<=m;i++)
       for(int j=1;j<=n;j++)
         f[i][j]=f[i-1][j]+f[i][j-1]-f[i-1][j-1]+a[i][j];
}
long long tinhtong(int x1,int y1,int x2,int y2){
    long long s;
    s=f[x2][y2]-f[x1-1][y2]-f[x2][y1-1]+f[x1-1][y1-1];
    return s;
}
void giai(){
    int k,x1,y1,x2,y2;
    long long res;
    cout<<k<<endl;
    for(int i=1;i<=k;i++){
            cin>>x1>>y1>>x2>>y2;
            res=tinhtong(x1,y1,x2,y2);
            cout<<res<<endl;
     }
}
int main(){
     nhap();
     tinhf();
     giai();
}
```

> *Ghi chú khi chép lại:* trong hàm `giai()` bản gốc viết `cout<<k<<endl;`, ý đúng là `cin>>k;`.

## 2. Tăng bảng con

### Bài 29. TANGBANG – Tăng bảng

Cho bảng **C** gồm **M \* N** số nguyên, ban đầu có giá trị **0**. Ta thực hiện **Q** truy vấn, mỗi truy vấn có dạng **a₁ b₁ a₂ b₂** sẽ tăng các phần tử trong bảng con có góc trái trên **(a₁, b₁)**, góc phải dưới **(a₂, b₂)** lên 1 đơn vị.

**Yêu cầu**: tìm giá trị lớn nhất có trong bảng.

**Input**
- Dòng đầu ghi 3 số nguyên dương **M, N, Q (1 ≤ M, N, Q ≤ 10³)**
- **Q** dòng tiếp theo, mỗi dòng ghi bốn số **a₁ b₁ a₂ b₂** mô tả một truy vấn **(1 ≤ a₁ ≤ a₂ ≤ M; 1 ≤ b₁ ≤ b₂ ≤ N)**

**Output:** Ghi giá trị lớn nhất của bảng.

**Giới hạn:**
- 75% test có **1 ≤ M, N, Q ≤ 100**
- 25% test không có giới hạn thêm.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 3 4 2<br>1 2 3 3<br>2 1 3 4 | 2 | Giá trị của bảng sau truy vấn 1:<br>0 1 1 0<br>0 1 1 0<br>0 1 1 0<br>Giá trị của bảng sau truy vấn 2:<br>0 1 1 0<br>1 2 2 1<br>1 2 2 1 |

**giải**

tính các phần tử của bảng sau Q truy vấn, rồi maxx

**sub 1**

với mỗi truy vấn

&nbsp;&nbsp;&nbsp;&nbsp;duyệt qua từng phần tử của bảng con a1 b1 a2 b2

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;tăng mỗi phần tử lên 1

tìm giá trị maxx của bảng

**sub 2**

![bảng con](../hinh/tangbang-sub2.png)

với mỗi truy vấn, ta cập nhật

```cpp
c[a1][b1]++;
c[a1][b2+1]--;
c[a2+1][b1]--;
c[a2+1][b2+1]++;
```

sau đó duyệt qua bảng c[] [] để cập nhật giá trị cho mỗi phần tử:

```cpp
for(int i=1;i<=m;i++){
    for(int j=1;j<=n;j++){
        c[i][j]+=c[i-1][j] + c[i][j-1] - c[i-1][j-1];
```

tìm giá trị maxx của bảng.

**code c++**

```cpp
#include <bits/stdc++.h>
#define ll long long

using namespace std;

int m,n,q,a1,b1,a2,b2;
int a[1005][1005], c[1005][1005];

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>m>>n>>q;
    for(int i=1;i<=q;i++){
        cin>>a1>>b1>>a2>>b2;
        c[a1][b1]++;
        c[a1][b2+1]--;
        c[a2+1][b1]--;
        c[a2+1][b2+1]++;
    }
    for(int i=1;i<=m;i++)
        for(int j=1;j<=n;j++)
            c[i][j]+=c[i-1][j] + c[i][j-1] - c[i-1][j-1];
    int maxx=0;
    for(int i=1;i<=m;i++)
        for(int j=1;j<=n;j++)
            if(c[i][j]>maxx) maxx = c[i][j];
    cout<<maxx;
}
```

## 3. Bảng hình thoi

### Bài 30. BHTHOI – Bảng hình thoi

Cho bảng số nguyên **n x n**. Cho **m** truy vấn, mỗi truy vấn gồm ba số **x y k,** yêu cầu tính tổng bảng con **hình thoi vuông** có tâm là ô **(x, y)** và đường chéo **2\*k + 1** (tính tổng các phần tử cách ô **(x, y)** không quá **k** theo khoảng cách Mahatan, **|x₁ – x| + |y₁ – y| ≤ k)**

**Input:**
- Dòng đầu ghi số nguyên dương **n (1 ≤ n ≤ 500)**
- **n** dòng sau, mỗi dòng ghi n số nguyên **aᵢ,ⱼ (|aᵢ,ⱼ| ≤ 10⁹)**
- dòng tiếp theo ghi số nguyên dương m là số lượng truy vấn **(1 ≤ m ≤ 10⁵)**
- **m** dòng tiếp theo, mỗi dòng ghi ba số nguyên dương **x y k** thể hiện một truy vấn **(1 ≤ x, y, k ≤ n).** Dữ liệu đảm bảo toàn bộ bảng hình thoi nằm trong bảng lớn.

**Output**: ghi m dòng, mỗi dòng là kết quả một truy vấn.

**Giới hạn:**
- 75% test có **m, k ≤ 100**
- 25% test không có giới hạn gì thêm

**Ví dụ:** (các số in đậm là hình thoi tâm (3, 3), k = 2)

| Input | Output |
|---|---|
| 5<br>2 2 **1** 4 5<br>4 **1 1 1** 9<br>**1 1 <u>1</u> 1 1**<br>2 **1 1 1** 5<br>6 7 **1** 9 2<br>3<br>3 3 2<br>2 2 1<br>2 3 1 | 13<br>9<br>5 |

**Giải, sub1**

Đọc các truy vấn x y k

&nbsp;&nbsp;&nbsp;&nbsp;For(int i=x-k;i<=x+k;i++)

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;For(int j=y-k;j<=j+k;j++)

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;If(abs(i-x)+abd(j-y)<=k)

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;S=s+a[i][j];

&nbsp;&nbsp;&nbsp;&nbsp;Cout<<s;

**giải, sub2**

https://youtu.be/_S8FgeWN8TE

chuyển bảng a[][] sang bảng b[][] theo quy tắc

với mỗi ô (x, y) bên bảng a, sẽ tương ứng với ô (u, v) bên bảng b theo công thức
- u = x – y + n
- v = x + y

ví dụ: x = 1, y = 1
- u = n
- v = 2

![Bảng a và bảng b sau khi xoay 45°](../hinh/bhthoi-xoay.png)

**code c++**

```cpp
#include<bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef double db;
const int N = 3e3 + 3;

int n,m;
ll a[1000][1000],b[1000][1000],f[1000][1000];
void nhap(){
    cin >> n;
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++) cin>>a[i][j];

}

void tinhf(int m, int n){
    for(int i=0;i<=m;i++) f[i][0]=0;
    for(int j=0;j<=n;j++) f[0][j]=0;
    for(int i=1;i<=m;i++)
          for(int j=1;j<=n;j++)
            f[i][j]=f[i-1][j]+f[i][j-1]-f[i-1][j-1]+b[i][j];
}

ll tinhtong(int x1,int y1,int x2,int y2){
    ll s;
    s=f[x2][y2]-f[x1-1][y2]-f[x2][y1-1]+f[x1-1][y1-1];
    return s;
}


void giai(){
    int u,v;
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++){
            u = i - j + n;
            v = i + j;
            b[u][v] = a[i][j];
        }
  /*  for(int i=1;i<=2*n;i++){
        for(int j=1;j<=2*n;j++){
            cout<<b[i][j]<<' ';
        }
        cout<<endl;
    }*/
    tinhf(2*n,2*n);
    int x,y,k,u1,v1,u2,v2,s;
    cin>>m;
    while(m--){
        cin>>x>>y>>k;
        u = x - y + n;
        v = x + y;
        u1 = u - k;v1 = v - k;
        u2 = u + k;v2 = v + k;
        s = tinhtong(u1,v1,u2,v2);
        cout<<s<<endl;
    }

}

int main(){
  //  freopen("a.inp","r",stdin);
  //  freopen("a.out","w",stdout);
    ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    nhap();
    giai();
}
```
