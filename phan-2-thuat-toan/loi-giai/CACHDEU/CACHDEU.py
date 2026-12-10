# CACHDEU - code Python (Phần 2, 03-cong-thuc-toan-hoc)
import sys
a, b, c = map(int, sys.stdin.read().split())
sd = (a - 1) // c * c + c        # số đầu: bội nhỏ nhất của c mà >= a
sc = b // c * c                  # số cuối: bội lớn nhất của c mà <= b
ssh = (sc - sd) // c + 1         # số số hạng (= 0 nếu không có bội nào)
print((sd + sc) * ssh // 2)
