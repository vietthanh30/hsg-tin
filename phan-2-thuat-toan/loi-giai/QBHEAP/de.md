# QBHEAP – Hàng đợi có độ ưu tiên

*Phần 2 – chương XIV. CTDL nâng cao ([14-ctdl-nang-cao.md](../../cpp/14-ctdl-nang-cao.md), bài 64)*

Cho trước một danh sách rỗng. Người ta xét hai thao tác trên danh sách đó:
- Thao tác **"+V"** (ở đây **V** là một số tự nhiên **<= 10⁹**): Nếu danh sách đang có ít hơn **15000** phần tử thì thao tác này bổ sung thêm phần tử **V** vào danh sách; Nếu không, thao tác này không có hiệu lực.
- Thao tác "-": Nếu danh sách đang không rỗng thì thao tác này loại bỏ tất cả các phần tử lớn nhất của danh sách; Nếu không, thao tác này không có hiệu lực.

**Yêu cầu**: Liệt kê những giá trị khác nhau có trong danh sách theo thứ tự giảm dần sau khi thực hiện dãy thao tác.

**Input**: Gồm nhiều dòng, mỗi dòng ghi một thao tác. Thứ tự các thao tác trên các dòng được liệt kê theo đúng thứ tự sẽ thực hiện. Có không quá **5\*10⁴** dòng.

**Output**
- Dòng 1: Ghi số lượng những giá trị khác nhau còn lại trong danh sách.
- Các dòng tiếp theo: Liệt kê những giá trị khác nhau đó theo thứ tự giảm dần, mỗi dòng 1 số.

**Ví dụ:**

| Input | Output |
|---|---|
| +1<br>+3<br>+2<br>+3<br>-<br>+4<br>+4<br>-<br>+2<br>+9<br>+7<br>+8<br>- | 4<br>8<br>7<br>2<br>1 |
