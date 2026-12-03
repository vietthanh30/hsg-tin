# CATHINH - Cắt hình (HSG9 Hà Nội 2024-2025, bài 1)
# Cắt được (M//K)*(N//K) hình vuông, phần còn lại = M*N - (M//K)*(N//K)*K*K.
# Python không tràn số nên không cần lo M*N tới 10^18.
import sys, os

def main():
    if os.path.exists("CATHINH.INP"):
        sys.stdin = open("CATHINH.INP"); sys.stdout = open("CATHINH.OUT", "w")
    m, n, k = map(int, sys.stdin.read().split())
    print(m * n - (m // k) * (n // k) * k * k)

main()
