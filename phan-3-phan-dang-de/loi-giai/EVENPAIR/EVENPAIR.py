# EVENPAIR - Cặp số chẵn. Đếm phần bù: tổng số cặp A <= B trừ số cặp có A, B cùng lẻ.
import sys, os

def main():
    if os.path.exists("EVENPAIR.INP"):
        sys.stdin = open("EVENPAIR.INP"); sys.stdout = open("EVENPAIR.OUT", "w")
    n = int(sys.stdin.read().split()[0])
    o = (n + 1) // 2                     # số số lẻ trong [1, n]
    print(n * (n + 1) // 2 - o * (o + 1) // 2)

main()
