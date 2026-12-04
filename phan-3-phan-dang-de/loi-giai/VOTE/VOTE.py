n = int(input())

hang = []

for _ in range(n):
    o = input().split()    # các ô của một phiếu
    h = "".join(o)

    # Có ô không hợp lệ dài nhiều ký tự: đổi về "X" hoặc "0"
    if len(h) != n:
        h = "".join("X" if x == "X" else "0" for x in o)

    hang.append(h)

# Ô (i, j) ở vị trí i * n + j; cột j là bang[j::n] (cắt và đếm đều chạy nhanh)
bang = "".join(hang)

d = [bang[j::n].count("X") for j in range(n)]

ma = max(d)
ds = [j + 1 for j in range(n) if d[j] == ma]

print(len(ds), ma)
print(*ds)
