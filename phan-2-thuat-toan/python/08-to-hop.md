# VIII. TOÁN TỔ HỢP

> 🐍 **Bản Python** — đề bài, ví dụ và ý tưởng giải giữ nguyên theo Cẩm nang; code được viết lại bằng Python và đã chạy thử với ví dụ của đề. Code C++/Pascal gốc: [bản C++](../cpp/08-to-hop.md).

> Bản gốc: [thuat_toan_NQV.pdf – trang 68](../thuat_toan_NQV.pdf#page=71)

## 1. Quy tắc cộng, nhân, tổ hợp,

video toán tổ hợp https://youtu.be/txKZuXgKcRY

Một lớp có A bạn nam, B bạn nữ. Yêu cầu đếm số cách:

a. Chọn 1 bạn để đi thi

có 2 trường hợp:

+ chọn bạn nam: A cách

+ chọn bạn nữ: B cách

**Quy tắc cộng**: tổng cộng có A + B cách chọn 1 bạn đi thi.

b. Chọn 2 bạn gồm 1 nam, 1 nữ để đi thi

An, Bình, Công &nbsp;&nbsp;&nbsp;&nbsp; Lan, Mai

**Quy tắc nhân:**

1 công việc chia thành 2 giai đoạn, giai đoạn 1 có A cách thực hiện, giai đoạn 2 có B cách. Thì để hoàn thành công việc sẽ có A \* B cách

c. Chọn 3 bạn nam để đi thi.

An, Bình, Công, Dũng, Tài

**Tổ hợp**: số cách chọn ra m phần tử trong 1 tập gồm n phần tử là C(m, n) = n! / (m! \* (n – m)!)

C(3, 5) = 5! / (3! \* (5 – 3)!) = (4 \* 5) / (1 \* 2) = 10 (cách)

### Bài 44. EVENPAIR – Cặp số chẵn

Cho một số nguyên dương **N**. Hãy đếm xem có bao nhiêu bộ số **(A, B)** thỏa mãn điều kiện sau:
- **1 ≤ A ≤ B ≤ N;**
- **A x B** là số chẵn

**Input:** gồm một dòng chứa một số nguyên dương **N (N ≤ 10⁹)**

**Output:** gồm một dòng chứa một số nguyên duy nhất là số bộ số thỏa mãn.

**Ràng buộc**:
- 60% test có **N ≤ 10³**;
- 20% test có **N ≤ 10⁶**;
- 20% test không có ràng buộc gì thêm.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 5 | 9 | Các bộ số thỏa mãn:<br>(1, 2); (1, 4); (2, 2); (2, 3); (2, 4); (2, 5); (3, 4); (4, 4); (4, 5) |

**Giải, tổ hợp**

https://youtu.be/iquD787cj8Y

Từ 1 đến N có

x = N/2 số chẵn

y = N - x số lẻ

a\*b là số chẵn có 2 trường hợp

**TH1: a và b cùng chẵn,**

&nbsp;&nbsp;&nbsp;&nbsp;+ a < b: ta lấy 2 trong x số chẵn,

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;số cặp = tổ hợp chập 2 của x = x! / (2!(x−2)!) = x(x−1)/2

&nbsp;&nbsp;&nbsp;&nbsp;+ a = b: ta có thêm x cặp.

tổng là u = x\*(x – 1)/2 + x

**TH2: 1 số chẵn, 1 số lẻ.**

Lấy 1 số chẵn trong x số, 1 số lẻ trong y số.

Tổng cộng có v = x\*y cặp.

Kết quả là tổng 2 trường hợp u + v.

**Code Python mẫu**

```python
import sys, os

def main():
    if os.path.exists("EVENPAIR.inp"):
        sys.stdin = open("EVENPAIR.inp", "r")
        sys.stdout = open("EVENPAIR.out", "w")
    n = int(sys.stdin.read())
    x = n // 2                   # số chẵn
    y = n - x                    # số lẻ
    u = x * (x - 1) // 2 + x     # cùng chẵn: a < b hoặc a = b
    v = x * y                    # một chẵn, một lẻ
    print(u + v)

main()
```

## 2. chỉnh hợp, hoán vị

d. Chọn 3 bạn nam đi thi, trong đó 1 bạn làm trưởng nhóm, 1 bạn phó nhóm, 1 bạn thành viên

An, Bình, Công, Dũng, Tài

(An, Bình, Công) khác cách (Công, Bình, An)

**Chỉnh hợp**: chọn m phần tử từ 1 tập gồm n phần tử, có xét thứ tự n! / (n – m)!

= 5! / (5 – 3)! = 3 \* 4 \* 5 = 60 (cách)

e. Chọn hết cả A bạn đi thi, mỗi bạn làm 1 nhiệm vụ khác nhau

**Hoán vị:** số cách xếp thứ tự của n phần tử là n!

5! = 120 (cách)

**Trong Python** (từ bản 3.8) có sẵn các hàm tính:

```python
import math
print(math.comb(5, 3))       # tổ hợp chập 3 của 5: 10
print(math.perm(5, 3))       # chỉnh hợp chập 3 của 5: 60
print(math.factorial(5))     # hoán vị: 5! = 120
from itertools import combinations, permutations
ds = ["An", "Binh", "Cong", "Dung", "Tai"]
print(len(list(combinations(ds, 3))), len(list(permutations(ds, 3))))   # 10 60 — liệt kê thật từng cách
```

Số nguyên Python không tràn nên `math.comb(1000, 500)` vẫn tính đúng (số có ~300 chữ số). Khi đề yêu cầu lấy dư cho 10⁹ + 7 với n lớn (10⁶), tính giai thừa lấy dư và nghịch đảo bằng `pow(x, MOD - 2, MOD)` thay vì tính số khổng lồ rồi mới lấy dư.
