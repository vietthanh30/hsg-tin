# Checker LIQLIS: có thể có nhiều dãy con tăng dài nhất – chấp nhận mọi dãy chỉ số hợp lệ.
def check(process_output, judge_output, judge_input=b'', **kwargs):
    try:
        inp = bytes(judge_input).split()
        n = int(inp[0])
        a = [0] + [int(x) for x in inp[1:1 + n]]
        best = int(bytes(judge_output).split()[0])
        out = bytes(process_output).split()
        if int(out[0]) != best:
            return False
        ids = [int(x) for x in out[1:]]
        if len(ids) != best or any(not 1 <= i <= n for i in ids):
            return False
        return all(ids[j] < ids[j + 1] and a[ids[j]] < a[ids[j + 1]] for j in range(best - 1))
    except (ValueError, IndexError):
        return False
