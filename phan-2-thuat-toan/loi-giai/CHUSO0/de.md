# CHUSO0 – Đếm chữ số 0 tận cùng của N!

*Phần 2 – chương VII. Số học ([07-so-hoc.md](../../cpp/07-so-hoc.md), bài 42)*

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
