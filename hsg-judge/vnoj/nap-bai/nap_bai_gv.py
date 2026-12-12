# Nạp bài dưới tên một giáo viên – giống tạo bài + tải bộ test trên web (giáo viên là người quản lý bài,
# có ProblemData + ProblemTestCase, init.yml sinh bằng ProblemDataCompiler) nên giáo viên sửa tiếp được trên web.
# Gói (thư mục) gồm: bai.json = [{ma, ten, nhom, nhom_ten, dang, nguon, de_md}], tests/<MA>/*.inp, *.out,
#                    loigiai/<MA>.cpp, <MA>.py (tuỳ chọn – nộp thử bằng tài khoản giáo viên).
# Chạy trên máy chủ: sudo -iu hsgj /srv/hsgj/venv/bin/python nap_bai_gv.py <gói> <tài khoản gv> [khong-nop]
# Chạy lại được: bài đã có thì cập nhật đề và bộ test.
import os, sys, io, json, time, zipfile
sys.path.insert(0, '/srv/hsgj/site')
os.environ['DJANGO_SETTINGS_MODULE'] = 'dmoj.settings'
import django; django.setup()
from django.core.files.base import ContentFile
from django.utils import timezone
from judge.models import (Problem, ProblemGroup, ProblemType, ProblemData, ProblemTestCase, Language,
                          LanguageLimit, Profile, Submission, SubmissionSource)
from judge.utils.problem_data import ProblemDataCompiler

D, GV = sys.argv[1], sys.argv[2]
gv = Profile.objects.get(user__username=GV)
bai = json.load(open(f'{D}/bai.json', encoding='utf-8'))
langs = list(Language.objects.all())
GHI_CHU = '\n\n> Trên hệ thống: **đọc từ bàn phím (stdin), ghi ra màn hình (stdout)** – không mở file `.INP/.OUT`.'
for b in bai:
    code = b['ma'].lower()
    g = ProblemGroup.objects.update_or_create(name=b['nhom'], defaults={'full_name': b['nhom_ten']})[0]
    p, moi = Problem.objects.update_or_create(code=code, defaults=dict(
        name=b['ten'], description=b['de_md'] + GHI_CHU, group=g, source=b['nguon'],
        time_limit=1.0, memory_limit=262144, points=100, partial=True, is_public=True,
        is_manually_managed=False))
    if p.date is None:
        p.date = timezone.now(); p.save()
    p.curators.add(gv)
    p.types.set([ProblemType.objects.get(name=b['dang'])]); p.allowed_languages.set(langs)
    for l in langs:
        if l.key in ('PY3', 'PYPY3'):
            LanguageLimit.objects.update_or_create(problem=p, language=l, defaults={'time_limit': 3.0, 'memory_limit': 262144})
    # Bộ test: zip 01.inp, 01.out, ... như khi giáo viên tải file zip lên trang "Sửa dữ liệu test"
    td = f"{D}/tests/{b['ma']}"
    ten = sorted(f[:-4] for f in os.listdir(td) if f.endswith('.inp'))
    buf = io.BytesIO()
    with zipfile.ZipFile(buf, 'w', zipfile.ZIP_DEFLATED) as z:
        for t in ten:
            z.write(f'{td}/{t}.inp', f'{t}.inp'); z.write(f'{td}/{t}.out', f'{t}.out')
    data, _ = ProblemData.objects.get_or_create(problem=p)
    if data.zipfile:
        data.zipfile.delete(save=False)
    data.zipfile.save(f'{code}.zip', ContentFile(buf.getvalue()), save=False)
    data.checker = 'standard'; data.save()
    ProblemTestCase.objects.filter(dataset=p).delete()
    for i, t in enumerate(ten, 1):
        ProblemTestCase.objects.create(dataset=p, order=i, type='C', input_file=f'{t}.inp', output_file=f'{t}.out',
                                       points=1, is_pretest=False)
    files = sorted(sum(([f'{t}.inp', f'{t}.out'] for t in ten), []))
    ProblemDataCompiler.generate(p, data, p.cases.order_by('order'), files)
    print(code, 'mới' if moi else 'cập nhật', '|', p.name, '|', g.full_name, '|', len(ten), 'test |',
          'init.yml', 'có' if os.path.exists(f'/srv/hsgj/problems/{code}/init.yml') else 'THIẾU')

if len(sys.argv) > 3 and sys.argv[3] == 'khong-nop':
    sys.exit(0)
# Nộp thử lời giải mẫu bằng tài khoản giáo viên
cpp, py = Language.objects.get(key='CPP17'), Language.objects.get(key='PY3')
subs = []
for b in bai:
    for ext, lang in (('cpp', cpp), ('py', py)):
        f = f"{D}/loigiai/{b['ma']}.{ext}"
        if not os.path.exists(f):
            continue
        s = Submission.objects.create(user=gv, problem=Problem.objects.get(code=b['ma'].lower()), language=lang)
        SubmissionSource.objects.create(submission=s, source=open(f, encoding='utf-8').read())
        s.judge(force_judge=True); subs.append((f"{b['ma']}.{ext}", s.id))
t0 = time.time()
while time.time() - t0 < 600:
    time.sleep(5)
    if all(Submission.objects.get(id=i).status in ('D', 'IE', 'CE', 'AB') for _, i in subs):
        break
for f, i in subs:
    r = Submission.objects.get(id=i)
    print(f'{f:14} #{i} {r.result} {r.case_points:g}/{r.case_total:g} điểm {r.points} time={r.time}')
