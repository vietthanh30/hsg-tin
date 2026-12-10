# XEPHINH – Xếp hình

*Phần 2 – chương III. Công thức toán học ([03-cong-thuc-toan-hoc.md](../../cpp/03-cong-thuc-toan-hoc.md), bài 19)*

Rằm tháng tám đang đến gần, Ban tổ chức hội thi Tin học trẻ cũng đang lên kế hoạch trang trí địa điểm thi theo chủ đề Trung thu.

Có **N** que tính với độ dài bằng nhau. Người ta dùng các que tính đó để xếp thành tháp lục giác và cho ban tổ chức biết tháp lục giác hoàn thiện có chiều cao lớn nhất là bao nhiêu. Chú ý: có thể sẽ có những que tính thừa.

**Input**: ghi số tự nhiên **N** là số que tính **(N ≤ 10⁹)**

**Output:** Số tầng cao nhất có thể xếp được

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 15 | 2 | ![tháp 2 tầng](../../hinh/xephinh-15.png)<br>sử dụng hết 15 que tính để xếp thành tháp lục giác có chiều cao bằng 2. |
| 32 | 3 | ![tháp 3 tầng](../../hinh/xephinh-32.png)<br>chỉ sử dụng hết 27 que tính, còn dư 5 que không thể xếp thêm một tầng nữa |
