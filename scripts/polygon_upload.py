#!/usr/bin/env python3
"""Đẩy bài Phần 3 lên Codeforces Polygon qua Polygon API.

    python3 scripts/polygon_upload.py CATHINH HOAHOC TG2
    python3 scripts/polygon_upload.py --dry CATHINH      # chỉ kiểm tra dữ liệu, không gửi gì
    python3 scripts/polygon_upload.py --chi-de CATHINH   # chỉ cập nhật đề (không tải lại test, lời giải)
    python3 scripts/polygon_upload.py --chi-phu-tro CATHINH   # chỉ gắn tag + test cho validator

Mỗi bài cần:
    phan-3-phan-dang-de/polygon/<BAI>/de.json        đề (dạng chữ, markup kiểu TeX của Polygon) + giới hạn
    phan-3-phan-dang-de/polygon/<BAI>/validator.cpp  kiểm tra input (testlib)
    phan-3-phan-dang-de/loi-giai/<BAI>/<BAI>.cpp     lời giải chính (sinh đáp án)
    phan-3-phan-dang-de/loi-giai/<BAI>/<BAI>.py      (tùy chọn) lời giải Python, Polygon kiểm tra với Python 3 và PyPy 3
    phan-3-phan-dang-de/loi-giai/<BAI>/tests/*.inp   test

Khóa API: tạo ở Polygon -> Settings -> API Keys, rồi lưu vào ~/.polygon-api.json
    {"key": "...", "secret": "..."}
(chmod 600, KHÔNG để trong repo).
"""
import hashlib, json, os, random, string, sys, time, urllib.parse, urllib.request, glob

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
P3 = os.path.join(ROOT, "phan-3-phan-dang-de")
API = "https://polygon.codeforces.com/api/"
KEYFILE = os.path.expanduser("~/.polygon-api.json")


class Polygon:
    def __init__(self, key, secret):
        self.key, self.secret = key, secret

    def call(self, method, **params):
        # Polygon chặn khi gọi dồn dập (HTTP 429): nghỉ giữa các lần gọi, bị chặn thì chờ rồi thử lại
        for lan in range(6):
            time.sleep(1.0)
            try:
                return self._call(method, **params)
            except RuntimeError as e:
                if "HTTP 429" not in str(e) or lan == 5:
                    raise
                cho = 30 * (lan + 1)
                print(f"  Polygon báo gọi quá nhiều, chờ {cho} giây rồi thử lại...")
                time.sleep(cho)

    def _call(self, method, **params):
        params = {k: ("true" if v is True else "false" if v is False else str(v)) for k, v in params.items()}
        params["apiKey"] = self.key
        params["time"] = str(int(time.time()))
        rand = "".join(random.choice(string.ascii_lowercase + string.digits) for _ in range(6))
        q = "&".join(f"{k}={v}" for k, v in sorted(params.items()))
        params["apiSig"] = rand + hashlib.sha512(f"{rand}/{method}?{q}#{self.secret}".encode()).hexdigest()
        data = urllib.parse.urlencode(params).encode()
        try:
            with urllib.request.urlopen(urllib.request.Request(API + method, data=data), timeout=300) as r:
                res = json.loads(r.read().decode())
        except urllib.error.HTTPError as e:
            body = e.read().decode(errors="replace")
            try:
                res = json.loads(body)
            except ValueError:
                raise RuntimeError(f"{method}: HTTP {e.code} {body[:200]!r}")
        if res.get("status") != "OK":
            raise RuntimeError(f"{method}: {res.get('comment', res)}")
        return res.get("result")


def load(bai):
    d = os.path.join(P3, "polygon", bai)
    de = json.load(open(os.path.join(d, "de.json"), encoding="utf-8"))
    val = open(os.path.join(d, "validator.cpp"), encoding="utf-8").read()
    sol = open(os.path.join(P3, "loi-giai", bai, f"{bai}.cpp"), encoding="utf-8").read()
    tests = sorted(glob.glob(os.path.join(P3, "loi-giai", bai, "tests", "*.inp")))
    if not tests:
        raise SystemExit(f"{bai}: không có test")
    return de, val, sol, tests


def the_va_test_validator(pg, pid, bai, tests):
    """Gắn thẻ (tag) và thêm test cho chính validator, để Polygon hết cảnh báo
    "No tags" / "No validator tests"."""
    dang = None
    for f in sorted(glob.glob(os.path.join(P3, "dang-*.md"))):
        if f" {bai} – " in open(f, encoding="utf-8").read():
            dang = os.path.basename(f).split("-")[1]          # dang-01-co-ban.md -> "01"
    tags = ["hsg-ha-noi"] + ([f"dang-{int(dang)}"] if dang else [])
    pg.call("problem.saveTags", problemId=pid, tags=",".join(tags))
    hop_le = open(tests[0], encoding="utf-8").read()
    vtests = [(hop_le, "VALID"),                 # test ví dụ: phải hợp lệ
              ("abc\n", "INVALID"),              # sai kiểu dữ liệu
              (hop_le + "0\n", "INVALID"),       # thừa dữ liệu ở cuối
              (hop_le.replace("\n", " \n", 1), "INVALID")]   # thừa dấu cách cuối dòng
    for k, (inp, verdict) in enumerate(vtests, 1):
        pg.call("problem.saveValidatorTest", problemId=pid, testIndex=k, testInput=inp, testVerdict=verdict)


def upload(pg, bai, chi_de=False, chi_phu_tro=False):
    de, val, sol, tests = load(bai)
    name = de["polygon_name"]
    found = [p for p in pg.call("problems.list", name=name) if p["name"] == name]
    if found:
        pid = found[0]["id"]; print(f"{bai}: đã có bài {name} (id {pid}), cập nhật")
    else:
        pid = pg.call("problem.create", name=name)["id"]; print(f"{bai}: tạo bài {name} (id {pid})")
    pg.call("problem.updateInfo", problemId=pid, inputFile="stdin", outputFile="stdout", interactive=False,
            timeLimit=de["time_limit_ms"], memoryLimit=de["memory_limit_mb"])
    # Lưu cùng nội dung tiếng Việt ở cả mục "vietnamese" và "english":
    # contest Codeforces thường chỉ hiển thị đề english/russian.
    for lang in ("vietnamese", "english"):
        pg.call("problem.saveStatement", problemId=pid, lang=lang, encoding="UTF-8",
                name=de["title"], legend=de["legend"], input=de["input"], output=de["output"], notes=de.get("notes", ""))
    if chi_phu_tro:
        the_va_test_validator(pg, pid, bai, tests)
        pg.call("problem.commitChanges", problemId=pid, minorChanges=True, message="Thêm tag và test cho validator")
        pg.call("problem.buildPackage", problemId=pid, full=False, verify=True)
        print(f"{bai}: đã thêm tag và test cho validator"); return
    if chi_de:
        pg.call("problem.commitChanges", problemId=pid, minorChanges=True, message="Cập nhật đề")
        pg.call("problem.buildPackage", problemId=pid, full=False, verify=True)
        print(f"{bai}: đã cập nhật đề"); return
    pg.call("problem.saveFile", problemId=pid, type="source", name="validator.cpp", file=val, sourceType="cpp.g++17")
    pg.call("problem.setValidator", problemId=pid, validator="validator.cpp")
    pg.call("problem.setChecker", problemId=pid, checker="std::wcmp.cpp")
    # cpp.g++17 trên Polygon là bản 32-bit, giống máy chấm thi HSG: lỡ dùng __int128 sẽ báo lỗi biên dịch ngay
    pg.call("problem.saveSolution", problemId=pid, name=f"{bai}.cpp", file=sol, sourceType="cpp.g++17", tag="MA")
    py = os.path.join(P3, "loi-giai", bai, f"{bai}.py")
    if os.path.exists(py):   # lời giải Python: Polygon chạy trên mọi test và báo nếu Python quá thời gian
        code = open(py, encoding="utf-8").read()
        pg.call("problem.saveSolution", problemId=pid, name=f"{bai}_py3.py", file=code, sourceType="python.3", tag="OK")
        pg.call("problem.saveSolution", problemId=pid, name=f"{bai}_pypy.py", file=code, sourceType="python.pypy3-64", tag="OK")
    samples = set(de.get("samples", [1]))
    for k, f in enumerate(tests, 1):
        pg.call("problem.saveTest", problemId=pid, testset="tests", testIndex=k,
                testInput=open(f, encoding="utf-8").read(), testUseInStatements=(k in samples))
    print(f"{bai}: đã tải {len(tests)} test ({len(samples)} test ví dụ)")
    # Test quá lớn để tải lên: Polygon tự sinh bằng generator (khai báo "generated_tests" trong de.json)
    gts = de.get("generated_tests", [])
    if gts:
        dong = []
        for i, g in enumerate(gts, len(tests) + 1):
            ten = g["generator"]
            code = open(os.path.join(P3, "polygon", bai, ten), encoding="utf-8").read()
            pg.call("problem.saveFile", problemId=pid, type="source", name=ten, file=code, sourceType="cpp.g++17")
            dong.append(f"{os.path.splitext(ten)[0]} {g['args']} > {i}")
        pg.call("problem.saveScript", problemId=pid, testset="tests", source="\n".join(dong))
        print(f"{bai}: thêm {len(gts)} test sinh trên Polygon")
    the_va_test_validator(pg, pid, bai, tests)
    pg.call("problem.commitChanges", problemId=pid, minorChanges=True, message="Tải lên từ repo HSG")
    pg.call("problem.buildPackage", problemId=pid, full=False, verify=True)
    print(f"{bai}: đã commit và yêu cầu build package (kiểm tra kết quả trên Polygon)")


def main():
    args = sys.argv[1:]
    dry = "--dry" in args
    chi_de = "--chi-de" in args
    chi_phu_tro = "--chi-phu-tro" in args
    names = [a for a in args if not a.startswith("--")]
    if not names:
        raise SystemExit(__doc__)
    if dry:
        for b in names:
            de, val, sol, tests = load(b)
            print(f"{b}: {de['polygon_name']} | {de['title']} | {len(tests)} test | TL {de['time_limit_ms']} ms | ML {de['memory_limit_mb']} MB")
        return
    if not os.path.exists(KEYFILE):
        raise SystemExit(f"Chưa có {KEYFILE} — xem hướng dẫn ở đầu file này")
    k = json.load(open(KEYFILE))
    pg = Polygon(k["key"], k["secret"])
    for b in names:
        upload(pg, b, chi_de, chi_phu_tro)


if __name__ == "__main__":
    main()
