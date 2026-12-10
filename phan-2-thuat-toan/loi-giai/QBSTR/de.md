# QBSTR – Xâu con chung dài nhất

*Phần 2 – chương X. Quy hoạch động ([10-quy-hoach-dong.md](../../cpp/10-quy-hoach-dong.md), bài 53)*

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
