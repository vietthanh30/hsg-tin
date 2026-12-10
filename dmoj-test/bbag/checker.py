# Checker BBAG (máy chấm DMOJ/VNOI, khai báo "checker: checker.py" trong init.yml):
# nhiều cách chọn đồ vật cùng đạt giá trị lớn nhất – chấp nhận mọi cách hợp lệ.
def check(process_output, judge_output, judge_input=b'', **kwargs):
    try:
        inp = bytes(judge_input).split()
        n, m = int(inp[0]), int(inp[1])
        w = [0] + [int(x) for x in inp[2:2 + 2 * n:2]]
        v = [0] + [int(x) for x in inp[3:3 + 2 * n:2]]
        best = int(bytes(judge_output).split()[0])
        out = bytes(process_output).split()
        if int(out[0]) != best:
            return False
        k = int(out[1])
        ids = [int(x) for x in out[2:]]
        if len(ids) != k or len(set(ids)) != k or any(not 1 <= i <= n for i in ids):
            return False
        return sum(w[i] for i in ids) <= m and sum(v[i] for i in ids) == best
    except (ValueError, IndexError):
        return False
