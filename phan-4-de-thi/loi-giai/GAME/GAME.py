n, k = map(int, input().split())
h = list(map(int, input().split()))

# f[i] = chi phí nhỏ nhất để đứng ở ô i
f = [0] * n

for i in range(1, n):
    hi = h[i]
    lo = max(0, i - k)

    # Viết bằng min(...) trên generator để Python chạy kịp
    f[i] = min(f[j] + abs(hi - h[j]) for j in range(lo, i))

print(f[n - 1])
