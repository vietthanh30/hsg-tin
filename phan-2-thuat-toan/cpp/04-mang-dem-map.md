# IV. MẢNG ĐẾM - MAP

> Bản gốc: [thuat_toan_NQV.pdf – trang 28](../thuat_toan_NQV.pdf#page=31)

## 1. Mảng đếm số nguyên

### Bài 21. SONN2 – Số nhỏ nhất 2

Cho **n** số nguyên **a₁, a₂, …, aₙ**. Tìm số nguyên nhỏ nhất chỉ xuất hiện đúng một lần trong dãy.

**Input:**
- Dòng một ghi số nguyên **n (1 ≤ n ≤ 10⁵)**
- Dòng hai ghi n số nguyên **a₁, a₂, …, aₙ. (-10¹⁸ ≤ aᵢ ≤ 10¹⁸)**

**Output:** ghi số tự nhiên nhỏ nhất xuất hiện đúng một lần trong dãy. Nếu không có số nào xuất hiện đúng một lần thì xuất "khong".

**Giới hạn:**
- 25% test có 0 ≤ aᵢ ≤ 3.
- 25% test có 0 ≤ aᵢ ≤ 10⁶.
- 25% test có -10⁶ ≤ aᵢ ≤ 10⁶.
- 25% test không có ràng buộc gì thêm.

**Ví dụ:**

| Input | Output |
|---|---|
| 6<br>1 -3 -5 1 -5 6 | -3 |
| 5<br>1 1 1 5 5 | khong |

**Giải**

https://youtu.be/43k9bwkJboI

đếm số lần xuất hiện của mỗi giá trị

tìm giá trị nhỏ nhất xuất hiện 1 lần

**subtask 1**

```
6
0 0 3 1 2 3
```

dùng 4 biến **d0, d1, d2, d3** để đếm số lần xuất hiện các giá trị 0, 1, 2, 3.

```cpp
cin>>n;
for(int i=1;i<=n;i++){
     cin>>x;
     if(x==0) d0++;
     if(x==1) d1++;
     if(x==2) d2++;
     if(x==3) d3++;
}
```

**subtask 2, 0 ≤ a[i] ≤ 10⁶**

tính mảng d[], với d[i] = số lần xuất hiện của giá trị i trong dãy số.

```cpp
int d[1000001]; //d[0], d[1], …, d[999999], d[1000000]

int main(){

     cin>>n;
     for(int i=1;i<=n;i++){
          cin>>x;
          d[x]++;
     }
     for(int i=0;i<=1000000;i++){
          if(d[i]==1){
               cout<<i;return 0;
          }
     }
     cout<<"khong";
}
```

<u>**sub 3 (-10⁶ ≤ aᵢ ≤ 10⁶.)**</u>

tính d[], d[i + 1000000] sẽ đếm số lần xuất hiện của giá trị i

vd: số lần xuất hiện của giá trị -3, sẽ được d[-3+1000000] đếm

số lần xuất hiện của giá trị -1000000, sẽ được d[-1000000+1000000] (d[0]) đếm

số lần xuất hiện của giá trị 1000000, sẽ được d[1000000+1000000] (d[2 000 000]) đếm

```cpp
int d[2000001]; //d[0], d[1], …, d[999999], d[2000000]

int main(){

     cin>>n;
     for(int i=1;i<=n;i++){
          cin>>x;
          d[x+1000000]++;
     }
     for(int i=-1000000;i<=1000000;i++){
          if(d[i+1000000]==1){
               cout<<i;return 0;
          }
     cout<<"khong";

}
```

<u>**sub 4**</u> **(-10⁹ ≤ aᵢ ≤ 10⁹)**

**map** gần giống như mảng 1 chiều, nhưng phần tử có thể mang chỉ số âm, có thể không cần đánh số liên tiếp.

```
7
1 -3 -5 1 -5 6 1000000000
d[]    2     1     2     1     1
      -5    -3     1     6     1000000000
```

**code c++**

```cpp
#include<bits/stdc++.h>
using namespace std;

int n, x;
long long a[1000005];

map<long long,int> d;

void nhap(){
    cin>>n;
    for(int i=1;i<=n;i++)  {
          cin>>a[i];
          d[a[i]]++;
    }
}

Void giai1(){
     For(auto u:d){
          If(u.second==1)
               Cout<<u.first;
               Return;
     }
}

void xuli(){
    long long mi = 1e9+1;
    for(int i=1;i<=n;i++){
        if(d[a[i]]==1 && a[i]<mi){
            mi = a[i];
        }
    }
    if(mi == 1e9 + 1)
        cout<<"khong";
    else cout<<mi;
}
int main(){
    freopen("b.inp","r",stdin);
    freopen("b.out","w",stdout);
    nhap();
    xuli();
}
```

> *Ghi chú khi chép lại:* hàm `giai1` giữ nguyên như bản gốc (viết hoa `Void/For/If/Cout/Return` nên không biên dịch được; ý đúng là `void`, `for`, `if`, `cout`, `return` và cần `{ }` bao quanh hai lệnh sau `if`).

## 2. Mảng đếm ký tự

### Bài 22. CHUCAI – Đếm chữ cái

Nhập xâu S, xuất ra số lần xuất hiện các chữ cái tiếng anh viết hoa trong S.

**Input:** xâu s dài không quá 255 kí tự

**Output:** số lượng các kí tự, mỗi kí tự và số lượng xuất trên một dòng, theo thứ tự A – Z.

| Input | Output |
|---|---|
| AABCAEEF12AbA | A 5<br>B 1<br>C 1<br>E 2<br>F 1 |

**Giải, video pc**

https://youtu.be/6KfHgQlvykY

Mỗi ký tự có 1 mã số cố định, gọi là mã ASCII

các ký tự 'A' … 'Z' có mã ascii tương ứng 65 … 90

dùng một mảng d[100] để đếm số lần xuất hiện một kí tự.

d[i] = số lần xuất hiện của ký tự có mã ASCII là i.

Ví dụ: d[65] đếm số chữ 'A', d[66] đếm số chữ 'B', …, d[90] đếm chữ 'Z'

Duyệt các kí tự của ***s***, nếu gặp kí tự là chữ cái viết hoa thì cập nhật phần tử trong d[] tương ứng.

Sau khi cập nhật d[], ta duyệt các ký tự 'A'... 'Z' và xuất ra các kí tự có d[] > 0

**code c mẫu**

```cpp
#include <bits/stdc++.h>
using namespace std;

int d[100]; // d[0], d[1], …, d[99]

string s;

int main(){
    cin>>s;
    for(int i=0;i<s.size();i++)
          if('A'<=s[i]&& s[i]<='Z') d[s[i]]++;
    for(int i='A';i<='Z';i++)
          if (d[i]>0)
               cout << char(i) << " " << d[i] << endl;
    }
}
```

**Code pascal mẫu**

```pascal
// chuyentin.pro - Lop hoc chuyen tin online

var i,n:longint;
    s:string;
    d:array['A'..'Z'] of longint;
    c:char;

begin
    //assign(input,'chucai.inp');reset(input);
    //Assign(output,'chucai.out');rewrite(output);
    readln(s);
    for i:=1 to length(s) do
          if ('A'<=s[i]) and (s[i]<='Z') then
               inc(d[s[i]]);
    for c:='A' to 'Z' do
          if d[c]>0 then writeln(c,' ',d[c]);
end.
```
