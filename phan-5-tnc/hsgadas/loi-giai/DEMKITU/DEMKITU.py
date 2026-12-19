s = input().strip()

# set(s): các kí tự khác nhau có trong s
for c in sorted(set(s)):
    print(c, s.count(c))
