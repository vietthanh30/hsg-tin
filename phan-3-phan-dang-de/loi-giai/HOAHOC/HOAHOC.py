# HOAHOC - Hóa học (HSG9 Hà Nội 2023-2024, bài 1)
# 3Fe + 2O2 -> Fe3O4: số mol sản phẩm = min(A // 3, B // 2) (chất nào hết trước quyết định).
# Dùng // (chia nguyên) — KHÔNG dùng / vì float sai với số tới 10^18.
import sys, os

def main():
    if os.path.exists("HOAHOC.INP"):
        sys.stdin = open("HOAHOC.INP"); sys.stdout = open("HOAHOC.OUT", "w")
    a, b = map(int, sys.stdin.read().split())
    print(min(a // 3, b // 2))

main()
