# BBAG – Cái túi

*Phần 2 – chương X. Quy hoạch động ([10-quy-hoach-dong.md](../../cpp/10-quy-hoach-dong.md), bài 52)*

![cái túi](../../hinh/bbag-tui.png)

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
