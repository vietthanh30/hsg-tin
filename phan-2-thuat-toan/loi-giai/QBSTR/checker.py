# Checker QBSTR: có thể có nhiều xâu con chung dài nhất – chấp nhận mọi xâu hợp lệ.
def la_xau_con(c, s):
    it = iter(s)
    return all(ch in it for ch in c)


def check(process_output, judge_output, judge_input=b'', **kwargs):
    try:
        a, b = (bytes(judge_input).replace(b'\r', b'').split(b'\n') + [b'', b''])[:2]
        best = int(bytes(judge_output).split()[0])
        out = bytes(process_output).replace(b'\r', b'').strip().split(b'\n')
        if int(out[0]) != best:
            return False
        c = out[1].strip() if len(out) > 1 else b''
        return len(c) == best and la_xau_con(c, a) and la_xau_con(c, b)
    except (ValueError, IndexError):
        return False
