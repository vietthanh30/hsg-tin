# EVENPAIR - code Python (Phần 2, 08-to-hop)
import sys, os

def main():
    n = int(sys.stdin.read())
    x = n // 2                   # số chẵn
    y = n - x                    # số lẻ
    u = x * (x - 1) // 2 + x     # cùng chẵn: a < b hoặc a = b
    v = x * y                    # một chẵn, một lẻ
    print(u + v)

main()
