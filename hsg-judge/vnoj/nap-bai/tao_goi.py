# Sinh gói nạp bài: 94 bài Phần 3–4 + 64 bài Phần 2 (Cẩm nang thuật toán): bai.json + de/*.png + loigiai/<MA>/*
# Chạy ở gốc repo HSG: python3 hsg-judge/vnoj/nap-bai/tao_goi.py <thư mục ra>
import re, json, os, shutil, sys
OUT = sys.argv[1]
for d in ('de', 'loigiai'): shutil.rmtree(f'{OUT}/{d}', ignore_errors=True); os.makedirs(f'{OUT}/{d}')
DANG = {'dang-01': 'co-ban', 'dang-02': 'so-hoc', 'dang-03': 'xau', 'dang-04': 'dem-cong-don',
        'dang-05': 'tham-lam', 'dang-06': 'qhd', 'dang-07': 'bang-loang'}
def nhom(kt):
    if kt.startswith('HSG'): return 'HSG9HN'
    if 'ĐHSP' in kt or 'KHTN' in kt: return 'TS10'
    if kt.startswith('THT'): return 'THTB'
    if kt.startswith('CG'): return 'CG'
    return 'DKT'
SAO = {'★': 1.0, '★★': 1.5, '★★★': 2.0}   # chỉ để hiện số sao trong đề; điểm bài trên site = 100
bai = []
t = open('phan-3-phan-dang-de/danh-sach-bai.md', encoding='utf-8').read()
for l in t.split('\n'):
    m = re.match(r'\| [^|]* \| \[(\w+)\]\((?:\.\./phan-4-de-thi/)?de-goc/\w+\.png\)[^|]*\| ([^|]+) \| ([^|]+) \| (\d+) \| (.*?) \| (★+) \|', l)
    if not m: continue
    ma, ten, kt, so, dang_cot, kho = [x.strip() for x in m.groups()]
    d = re.search(r'\((dang-0\d)', dang_cot)
    bai.append(dict(ma=ma, ten=ten, ky_thi=f'{kt} – Bài {so}', nhom=nhom(kt),
                    dang=DANG[d.group(1)] if d else 'co-ban', diem=SAO[kho], anh=True))
# Đề kiểm tra (Phần 4): đề chữ trong de-kiem-tra-0N.md
DE_KT = [('phan-4-de-thi/de-kiem-tra-01.md', 'Đề kiểm tra số 1 (HSG 9 TP Đà Nẵng 2022–2023)',
          (('UTS', 'so-hoc'), ('DKT', 'xau'), ('NTDX', 'so-hoc'))),          # TONGHV: dùng bài Phần 2
         ('phan-4-de-thi/de-kiem-tra-02.md', 'Đề kiểm tra số 2',
          (('CDIV', 'so-hoc'), ('GIFT', 'qhd'), ('GAME', 'qhd')))]
for f, ten_de, ds in DE_KT:
    dk = open(f, encoding='utf-8').read()
    for ma, dang in ds:
        m = re.search(rf'## Bài \d\. {ma} – ([^\n]+)\n(.*?)\n<details>', dk, re.S)
        bai.append(dict(ma=ma, ten=m.group(1).strip(), ky_thi=ten_de, nhom='DKT', dang=dang,
                        diem=2.0 if ma == 'GAME' else 1.5, anh=False, de_md=m.group(2).strip().rstrip('-').strip()))
# ảnh đề + lời giải
P1 = {'TIMXAU': ('phan-1-kien-thuc/cpp/05-xau-ky-tu.md', 'Lời giải 5.4'),
      'DCC': ('phan-1-kien-thuc/cpp/04-mang-vector-struct.md', 'Lời giải 4.4')}
for b in bai:
    ma = b['ma']
    for g in ('phan-3-phan-dang-de/de-goc', 'phan-4-de-thi/de-goc'):
        if b['anh'] and os.path.exists(f'{g}/{ma}.png'): shutil.copy(f'{g}/{ma}.png', f'{OUT}/de/{ma}.png')
    assert not b['anh'] or os.path.exists(f'{OUT}/de/{ma}.png'), ma
    assert os.path.exists(f'dmoj-test/{ma.lower()}/init.yml'), ma
    os.makedirs(f'{OUT}/loigiai/{ma}')
    for g in ('phan-3-phan-dang-de/loi-giai', 'phan-4-de-thi/loi-giai'):
        for ext in ('cpp', 'py'):
            if os.path.exists(f'{g}/{ma}/{ma}.{ext}'): shutil.copy(f'{g}/{ma}/{ma}.{ext}', f'{OUT}/loigiai/{ma}/')
    if ma in P1:
        f, nhan = P1[ma]; s = open(f, encoding='utf-8').read()
        code = re.search(r'```cpp\n(.*?)```', s[s.index(nhan):], re.S).group(1)
        open(f'{OUT}/loigiai/{ma}/{ma}.cpp', 'w').write(code)
# Phần 2 – Cẩm nang thuật toán: đề trong loi-giai/<MA>/de.md (ảnh ở phan-2-thuat-toan/hinh/)
DANG_P2 = {'01': 'co-ban', '02': 'so-hoc', '03': 'so-hoc', '04': 'dem-cong-don', '05': 'dem-cong-don',
           '06': 'dem-cong-don', '07': 'so-hoc', '08': 'so-hoc', '09': 'tham-lam', '10': 'qhd', '11': 'vet-can',
           '12': 'ctdl', '13': 'bang-loang', '14': 'ctdl'}
P2 = 'phan-2-thuat-toan/loi-giai'
co = {b['ma'] for b in bai}
for ma in sorted(os.listdir(P2)):
    f = f'{P2}/{ma}/de.md'
    if ma in co or not os.path.exists(f) or not os.path.isdir(f'{P2}/{ma}/tests'):
        continue
    md = open(f, encoding='utf-8').read()
    ten = md.split('\n', 1)[0].split(' – ', 1)[1].strip()
    chuong = re.search(r'\]\(\.\./\.\./cpp/(\d\d)-', md).group(1)
    nguon = re.search(r'^\*(.*)\*$', md, re.M).group(1)
    than = md.split('\n', 3)[3].strip()
    for anh in re.findall(r'\(\.\./\.\./hinh/([^)]+)\)', than):
        shutil.copy(f'phan-2-thuat-toan/hinh/{anh}', f'{OUT}/de/p2-{anh}')
    than = re.sub(r'\(\.\./\.\./hinh/([^)]+)\)', r'(/media/de/p2-\1)', than)
    bai.append(dict(ma=ma, ten=ten, ky_thi=re.sub(r' \(\[.*?\]\(.*?\), ', ' (', nguon), nhom='CNTT',
                    dang=DANG_P2[chuong], diem=0, anh=False, de_md=than, phan=2))
    os.makedirs(f'{OUT}/loigiai/{ma}')
    for ext in ('cpp', 'py'):
        if os.path.exists(f'{P2}/{ma}/{ma}.{ext}'):
            shutil.copy(f'{P2}/{ma}/{ma}.{ext}', f'{OUT}/loigiai/{ma}/')
    assert os.path.exists(f'dmoj-test/{ma.lower()}/init.yml'), ma
# Subtask (nếu có loi-giai/<MA>/subtask.txt): ghi vào đề trên site
for b in bai:
    for g in ('phan-3-phan-dang-de/loi-giai', 'phan-4-de-thi/loi-giai', 'phan-2-thuat-toan/loi-giai'):
        f = f"{g}/{b['ma']}/subtask.txt"
        if os.path.exists(f):
            b['subtask'] = [[int(x.split('|')[0]), x.split('|')[2].strip()] for x in open(f, encoding='utf-8')
                            if x.strip() and not x.startswith('#')]
            break
json.dump(bai, open(f'{OUT}/bai.json', 'w', encoding='utf-8'), ensure_ascii=False, indent=1)
n_cpp = sum(1 for b in bai if os.path.exists(f"{OUT}/loigiai/{b['ma']}/{b['ma']}.cpp"))
n_py = sum(1 for b in bai if os.path.exists(f"{OUT}/loigiai/{b['ma']}/{b['ma']}.py"))
import collections
print(len(bai), 'bài (Phần 2:', sum(b.get('phan') == 2 for b in bai), '); ảnh', len(os.listdir(f'{OUT}/de')), '; cpp', n_cpp, '; py', n_py)
print(collections.Counter(b['nhom'] for b in bai), collections.Counter(b['dang'] for b in bai))
print([b['ma'] for b in bai if not os.listdir(f"{OUT}/loigiai/{b['ma']}")])
