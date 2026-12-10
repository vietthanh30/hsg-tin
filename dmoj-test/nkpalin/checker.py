# Checker NKPALIN: có thể có nhiều xâu con đối xứng dài nhất – chấp nhận mọi xâu hợp lệ.
def la_xau_con(c, s):
    it = iter(s)
    return all(ch in it for ch in c)


def check(process_output, judge_output, judge_input=b'', **kwargs):
    s = bytes(judge_input).split()[0] if bytes(judge_input).split() else b''
    best = bytes(judge_output).split()
    best = best[0] if best else b''
    out = bytes(process_output).split()
    if len(out) > 1:
        return False
    c = out[0] if out else b''
    return len(c) == len(best) and c == c[::-1] and la_xau_con(c, s)
