# I. CÁC KỸ THUẬT CẦN LƯU Ý

> Cẩm nang thuật toán – tài liệu lý thuyết dành cho học sinh chuyên Tin · https://oj.chuyentin.pro/contest/thuattoan
> Bản gốc: [thuat_toan_NQV.pdf – trang 1](../thuat_toan_NQV.pdf#page=4)

## 1. Sử dụng codeblock, nhập/xuất file

Link tải **codeblock**: https://www.fosshub.com/Code-Blocks.html?dwl=codeblocks-20.03mingw-setup.exe

Xem video nhập/xuất file: https://youtu.be/lTSKL6tu8gk

### Bài 1. FDTHCN – Diện tích hình chữ nhật (nhập/xuất từ file)

```cpp
#include <bits/stdc++.h>
using namespace std;

long long cd, cr, s;

int main(){
    // freopen("dthcn.inp","r",stdin);
    // freopen("dthcn.out","w",stdout);

    cin>>cd>>cr;
    s = cd * cr;
    cout<<s;
}
```

## 2. Đọc xâu với getline, cin ()

### Bài 2. CBXAUMAX – Xâu lớn nhất và dài nhất

Cho **N** xâu **a₁, a₂, a₃, a₄, …, a_N**.

**Yêu cầu:**
1. Tìm xâu lớn nhất theo thứ tự từ điển.
2. Tìm xâu dài nhất.

**Input:**
- Dòng 1: số **N (N ≤ 1000)**
- **N** dòng sau: mỗi dòng chứa một xâu.

**Output**
- Dòng 1: xâu lớn nhất.
- Dòng 2: xâu dài nhất.

**Giới hạn**: 50% test các xâu không chứa dấu cách (khoảng trắng) bên trong các xâu

**Ví dụ:**

| Input | Output |
|---|---|
| 4<br>Truong<br>Luong<br>The<br>Vinh | Vinh<br>Truong |
| 4<br>tin hoc tre<br>tinhoctre.vn<br>lap trinh thieu nhi<br>chuyentinpro | tinhoctre.vn<br>lap trinh thieu nhi |

**Giải**
- Nếu dùng **cin** để đọc xâu thì sẽ không lưu được dấu cách (khoảng trắng)
- Dùng **getline(cin,s)** để đọc 1 xâu có chứa dấu cách vào biến s.

Khai báo một mảng ***a***, mỗi phần tử ***a[i]*** lưu 1 xâu. Nhập input để lưu các xâu vào a[]

```cpp
string a[1000],s;

void nhap(){
    cin >> n;
    getline(cin,s); //de con tro input nhay xuong dong tiep theo
    for(int i=1;i<=n;i++)
        getline(cin,a[i]);
}
```

| a[] | Truong | Luong | The | Vinh | | … | |
|---|---|---|---|---|---|---|---|
| | 1 | 2 | 3 | 4 | 5 | … | 1000 |

1) Gọi ***maxx*** là **chỉ số** của phần tử lớn nhất cần tìm, lúc đầu xem a[1] là xâu lớn nhất, khởi tạo ***maxx:=1***;

Duyệt qua a[2], …, a[n], so sánh từng phần tử a[i] với a[maxx], nếu a[i] > a[maxx] thì cập nhật maxx:=i

2) Tương tự đặt ***dmax*** là chỉ số xâu dài nhất cần tìm, lúc đầu xem ***a[1]*** là xâu dài nhất, khởi tạo ***dmax:=1***

Duyệt qua ***a[2], …, a[n],*** so sánh độ dài từng phần tử a[i] với a[dmax], nếu length(a[i]) > length(a[dmax]) thì cập nhật dmax:=i.

**Code c++**

```cpp
#include <bits/stdc++.h>
using namespace std;

string a[100];
int n;
void nhap(){
    cin >> n;
    string s;
    getline(cin,s); // nhay con tro xuong dong thu 2
    for(int i=0;i<n;i++) getline(cin,a[i]);
}
void xau_lon_nhat(){
    int max=0;
    for(int i=1;i<n;i++)
        if(a[i]>a[max]) max=i;
    cout << a[max] << endl;
}

void xau_dai_nhat(){
    int max=0;
    for(int i=1;i<n;i++)
        if(a[i].length()>a[max].length()) max=i;
    cout << a[max] << endl;
}

int main(){
    freopen("cbxaumax.inp","r",stdin);
    freopen("cbxaumax.out","w",stdout);
    nhap();
    xau_lon_nhat();
    xau_dai_nhat();
}
```

## 3. Đọc input không biết số dòng

### Bài 3. TONGDSN – Tổng dãy số nguyên

Cho một danh sách các số nguyên. Yêu cầu tính tổng các số nguyên đó.

**Input:** gồm nhiều dòng, mỗi dòng ghi 1 số nguyên không quá 1000, có không quá 10⁵ dòng.

**Output**: ghi tổng các số nguyên

**Ví dụ:**

| Input | Output |
|---|---|
| 1<br>3<br>2 | 6 |
| 5<br>2<br>4<br>1<br>7 | 19 |

**Giải**

Dùng while(cin >> x)

**Code c++**

```cpp
#include <bits/stdc++.h>
using namespace std;
int x,s;
int main(){
    s = 0;
    while(cin >> x)
        s = s + x;
    cout<<s;
}
```

## 4. Chuyển xâu chữ số thành số nguyên

### Bài 4. TONGSN – Tổng các số nguyên

Cho một xâu **S** gồm các chữ cái **'a' … 'z'** và các ký tự chữ số **'0' … '9'**. Tính tổng các số nguyên được tạo bởi các đoạn con kí tự số liên tiếp trong xâu **S**.

**Input**: xâu **S**, không có quá **15** kí tự số liên tiếp, độ dài không quá **10⁵** kí tự

**Output**: tổng các số nguyên lấy ra từ xâu **S**

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| a12b543cd7 | 562 | 12 + 543 + 7 = 562 |

**Giải**

mỗi ký tự có 1 mã ASCII cố định, vd: 'A' là 65, 'a' là 97, …, '0' là 48, '1' là 49, …, '9' là 57

hàm **int(c)** để lấy mã ASCII của kí tự c, vd: int('1') là 49, int ('A') là 65

chuyển 1 kí tự số c thành 1 số x

```
x = int(c) - 48
```

để nối 1 chữ số k vào sau số nguyên x ta dùng công thức x * 10 + k

12 * 10 + 3 = 123

Viết hàm **long long xau_thanh_so(string x)** để tạo ra số nguyên từ xâu x

lấy từng đoạn con chữ số trong xâu s để chuyển thành số nguyên và cộng.

**code**

```cpp
long long xau_thanh_so(string x){
    long long s = 0;
    for(int i = 0; i < x.size();i++){
        s = s * 10 + (int(x[i]) - 48);
    return s;
}

void giai(){
    long long res = 0;
    string t="";
    for(int i = 0; i < s.size();i++){
        if('0' <= s[i] && s[i] <= '9'){
            t = t + s[i];
        }
        else{
            if(t != "") res = res + xau_thanh_so(t);
            t="";
        }
}
```

> *Ghi chú khi chép lại:* đoạn code trên được giữ đúng như bản gốc (hàm `xau_thanh_so` thiếu dấu `}` đóng vòng `for`; hàm `giai` chưa cộng số cuối cùng nếu xâu kết thúc bằng chữ số và chưa in `res`).

**Lưu ý**

Các kỳ thi hiện nay thường chấm bài bằng phần mềm THEMIS. Trong C++ có hàm **stoi(s)** để chuyển xâu s thành số nguyên nhưng 1 số bản THEMIS cũ khi chấm bài không nhận hàm này. Bản THEMIS 1.9.8 thì chấm được.

## 5. Chuyển số thành xâu

> **Công dụng**: chuyển số số nguyên thành xâu kí tự
> **Lưu ý:** Các kỳ thi hiện nay thường chấm bài bằng phần mềm THEMIS. Trong C++ có hàm **to_string(x)** để chuyển số x thành xâu kí tự nhưng 1 số bản THEMIS cũ khi chấm bài không nhận hàm này. Bản THEMIS 1.9.8 thì chấm được.

### Bài 5. FINDDIGIT – Tìm chữ số thứ N

Cho hai số tự nhiên **A** và **N**. Viết liên tiếp các số tự nhiên từ số **A** và cùng tính chẵn lẻ với **A** trên một đường thẳng.

**Yêu cầu:** chữ số thứ **N** là bao nhiêu.

**Input**: Dữ liệu nhập vào từ bàn phím gồm hai dòng:
- Dòng thứ nhất chứa một số tự nhiên **A**
- Dòng thứ hai chứa một số tự nhiên **N (A, N ≤ 10⁹)**

**Output**: In ra màn hình một số duy nhất là số ở vị trí thứ **N.**

**Giới hạn:**
- 75% số test có **N ≤ 10⁴.**
- 25% số test còn lại không có giới hạn gì thêm

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 12<br>3 | 1 | Khi A = 12, N = 3 thì ta có dãy số 12141618202224 ….<br>Số ở vị trí thứ 3 là 1. |
| 7<br>8 | 5 | Khi A = 7, N = 8 thì ta có dãy 7911131517 …<br>Số ở vị trí thứ 8 là 5. |

**giải, sub1, cách 1, dùng to_string**

tạo ra xâu chứa dãy chữ số như mô tả đề bài

xuất kí tự thứ K

**code c++**

```cpp
#include <bits/stdc++.h>
using namespace std;
#define ll long long

ll k,L,R,res,m,x,a;
string s="";

void sub1(){
    string si;
    int i=a;
    while(s.size()<k){
        si=to_string(i);
        s=s+si;
        i=i+2;
    }

    cout<<s[k-1];
}


int main(){
    cin>>a>>k;
    sub1();
}
```

## 6. Độ phức tạp (chi phí) thuật toán

*(Mục này để trống trong bản gốc.)*
