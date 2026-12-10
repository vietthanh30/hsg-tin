# CHUCAI - code Python (Phần 2, 04-mang-dem-map)
s = input()
d = [0] * 100                         # d[i] đếm ký tự có mã ASCII i
for c in s:
    if "A" <= c <= "Z":
        d[ord(c)] += 1
for i in range(ord("A"), ord("Z") + 1):
    if d[i] > 0:
        print(chr(i), d[i])
