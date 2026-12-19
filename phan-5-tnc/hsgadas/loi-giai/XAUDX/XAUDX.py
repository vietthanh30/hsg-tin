s = input().strip()
n = len(s)

# Mở rộng sang hai bên từ mỗi tâm: tâm là một kí tự (j = i) hoặc giữa hai kí tự (j = i + 1)
ans = 1
for tam in range(n):
    for le in range(2):
        i = tam
        j = tam + le
        while i >= 0 and j < n and s[i] == s[j]:
            i -= 1
            j += 1
        ans = max(ans, j - i - 1)

print(ans)
