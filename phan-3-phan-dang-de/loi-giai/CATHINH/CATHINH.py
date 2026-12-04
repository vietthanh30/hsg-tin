m = int(input())
n = int(input())
k = int(input())

so_hang = m // k
so_cot = n // k
dt_cat = so_hang * so_cot * k * k
dt_con = m * n - dt_cat

print(dt_con)
