# Nạp 94 bài vào site + nộp toàn bộ lời giải mẫu.
# Chạy trên máy chủ: sudo -iu hsgj /srv/hsgj/venv/bin/python nap_bai.py <thư mục gói do tao_goi.py sinh>
# Chạy lại được: bài đã có thì cập nhật; mỗi lần chạy nộp lại toàn bộ lời giải.
import os, sys, time, json, collections
sys.path.insert(0, '/srv/hsgj/site')
os.environ['DJANGO_SETTINGS_MODULE'] = 'dmoj.settings'
import django; django.setup()
from django.contrib.auth.models import User
from judge.models import (Problem, ProblemGroup, ProblemType, Language, LanguageLimit, Profile,
                          Submission, SubmissionSource)

D = sys.argv[1] if len(sys.argv) > 1 else '/tmp/hsgj-nap94'
bai = json.load(open(f'{D}/bai.json', encoding='utf-8'))
NHOM = {'HSG9HN': 'HSG lớp 9 TP Hà Nội', 'TS10': 'Tuyển sinh 10 chuyên Tin', 'THTB': 'Tin học trẻ bảng B',
        'CG': 'HSG 9 quận Cầu Giấy', 'DKT': 'Đề kiểm tra', 'CNTT': 'Cẩm nang thuật toán (Phần 2)'}
DANG = {'co-ban': '1. Cơ bản – mô phỏng', 'so-hoc': '2. Số học – chữ số', 'xau': '3. Xâu',
        'dem-cong-don': '4. Đếm – cộng dồn', 'tham-lam': '5. Sắp xếp – tham lam – nhị phân',
        'qhd': '6. Quy hoạch động', 'bang-loang': '7. Bảng – loang – tập đoạn',
        'vet-can': '8. Vét cạn – quay lui', 'ctdl': '9. Cấu trúc dữ liệu'}
g = {k: ProblemGroup.objects.update_or_create(name=k, defaults={'full_name': v})[0] for k, v in NHOM.items()}
ty = {k: ProblemType.objects.update_or_create(name=k, defaults={'full_name': v})[0] for k, v in DANG.items()}
langs = list(Language.objects.all())
py3 = [l for l in langs if l.key in ('PY3', 'PYPY3')]
# Đề không ghi giới hạn; lời giải trong sách cần nhiều hơn 1 s trong máy chấm (đo 10/12/2026)
GIOI_HAN = {'itable1': 2.0, 'grobot': 4.0}
GHI_CHU = '\n\n> Trên hệ thống: **đọc từ bàn phím (stdin), ghi ra màn hình (stdout)** – không mở file `.INP/.OUT`.'
for b in bai:
    code = b['ma'].lower()
    sao = ' · Độ khó: ' + '★' * {1.0: 1, 1.5: 2, 2.0: 3}[b['diem']] if b['diem'] else ''
    head = f"**{b['ky_thi']}** · Dạng: {DANG[b['dang']][3:]}{sao}\n\n"
    body = f"![Đề {b['ma']}](/media/de/{b['ma']}.png)" if b['anh'] else b['de_md']
    if b.get('subtask'):
        body += '\n\n**Chấm theo subtask** (đúng hết các test của subtask mới được điểm subtask đó):\n' + \
            '\n'.join(f'- Subtask {i}: {d} điểm – {dk}' for i, (d, dk) in enumerate(b['subtask'], 1))
    p, moi = Problem.objects.update_or_create(code=code, defaults=dict(
        name=b['ten'], description=head + body + GHI_CHU, group=g[b['nhom']],
        time_limit=1.0, memory_limit=262144, points=100, partial=True, is_public=True,
        is_manually_managed=True))   # test chép thẳng vào thư mục bài (không qua trang "Sửa dữ liệu test");
    # thiếu cờ này trang bài báo "Bài tập này chưa có dữ liệu test" và không cho nộp   # cần DMOJ_PROBLEM_MAX_PROBLEM_POINTS = 100
    p.types.set([ty[b['dang']]]); p.allowed_languages.set(langs)
    if code in GIOI_HAN: Problem.objects.filter(id=p.id).update(time_limit=GIOI_HAN[code])
    for l in py3:
        LanguageLimit.objects.update_or_create(problem=p, language=l, defaults={'time_limit': 3.0, 'memory_limit': 262144})
ProblemType.objects.filter(name='thu').delete()
ProblemGroup.objects.filter(name='HSG9').delete()
print('Bài trên site:', Problem.objects.count())

admin = User.objects.get(username='admin'); prof = Profile.objects.get(user=admin)
cpp, py = Language.objects.get(key='CPP17'), Language.objects.get(key='PY3')
subs = []
CHI = sys.argv[2] if len(sys.argv) > 2 else ''     # 'p2': chỉ nộp lời giải Phần 2; 'khong-nop': không nộp;
CHI_MA = set(CHI.split(',')) if CHI not in ('', 'p2', 'khong-nop') else set()   # 'UTS,DKT': chỉ nộp các bài này
if CHI == 'khong-nop':
    sys.exit(0)
for b in bai:
    if (CHI == 'p2' and b.get('phan') != 2) or (CHI_MA and b['ma'] not in CHI_MA):
        continue
    for ext, lang in (('cpp', cpp), ('py', py)):
        f = f"{D}/loigiai/{b['ma']}/{b['ma']}.{ext}"
        if not os.path.exists(f): continue
        s = Submission.objects.create(user=prof, problem=Problem.objects.get(code=b['ma'].lower()), language=lang)
        SubmissionSource.objects.create(submission=s, source=open(f).read())
        s.judge(force_judge=True)
        subs.append((f"{b['ma']}.{ext}", s.id))
print('Đã nộp:', len(subs)); sys.stdout.flush()
t0 = time.time()
while time.time() - t0 < 1800:
    time.sleep(10)
    st = collections.Counter(Submission.objects.get(id=i).status for _, i in subs)
    if sum(v for k, v in st.items() if k in ('D', 'IE', 'CE', 'AB')) == len(subs): break
print(f'Chấm xong sau {time.time() - t0:.0f}s')
kq = collections.Counter(); loi = []
for f, i in subs:
    r = Submission.objects.get(id=i); kq[r.result] += 1
    if r.result != 'AC':
        loi.append(f'{f:18} #{i:<4} {r.status} {r.result} {r.case_points:g}/{r.case_total:g} time={r.time} mem={r.memory}')
print('Kết quả:', dict(kq))
print('\n'.join(loi) or 'Tất cả AC')
