# LINEGAME – Trò chơi với băng số

*Phần 2 – chương X. Quy hoạch động ([10-quy-hoach-dong.md](../../cpp/10-quy-hoach-dong.md), bài 51)*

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
| 7<br>4 9 2 4 1 3 7 | 17 | ![Những ô được chọn](../../hinh/linegame.png) |
