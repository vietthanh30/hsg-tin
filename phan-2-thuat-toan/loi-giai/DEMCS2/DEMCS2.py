# DEMCS2 - code Python (Phần 2, 03-cong-thuc-toan-hoc)
n = int(input())
k = len(str(n))                        # số chữ số của n
print(k * (n + 1) - int("1" * k))      # "1" * k = "111...1" (k chữ số 1)
