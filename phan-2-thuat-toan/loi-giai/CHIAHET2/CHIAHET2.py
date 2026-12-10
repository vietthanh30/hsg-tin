# CHIAHET2 - code Python (Phần 2, 03-cong-thuc-toan-hoc)
import sys
k, a, b = map(int, sys.stdin.read().split())
print(b // k - (a - 1) // k)
