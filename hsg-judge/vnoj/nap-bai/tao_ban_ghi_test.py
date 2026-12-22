# Tạo ProblemData + ProblemTestCase cho bài chỉ có init.yml/zip trên đĩa (nạp bằng nap_bai.py).
# Không ghi lại init.yml, không đụng file zip. Bỏ qua bài dùng checker riêng.
import os, sys, yaml
from django.db import transaction
from judge.models import Problem, ProblemData, ProblemTestCase, problem_data_storage

GHI = os.environ.get('GHI') == '1'
tong_bai = tong_dong = 0; bo_qua = []
with transaction.atomic():
    for p in Problem.objects.filter(cases__isnull=True).order_by('code'):
        f = f'/srv/hsgj/problems/{p.code}/init.yml'
        if not os.path.exists(f):
            bo_qua.append((p.code, 'không có init.yml')); continue
        y = yaml.safe_load(open(f))
        if y.get('checker') != 'standard':
            bo_qua.append((p.code, 'checker ' + str(y.get('checker')))); continue
        zip_name = f"{p.code}/{y['archive']}"
        if not problem_data_storage.exists(zip_name):
            bo_qua.append((p.code, 'không có zip')); continue
        data, _ = ProblemData.objects.get_or_create(problem=p)
        data.zipfile.name = zip_name; data.checker = 'standard'; data.save()
        order = 0; rows = []
        for c in y['test_cases']:
            if 'batched' in c:
                order += 1; rows.append(ProblemTestCase(dataset=p, order=order, type='S', points=c['points'], is_pretest=False))
                for b in c['batched']:
                    order += 1; rows.append(ProblemTestCase(dataset=p, order=order, type='C', input_file=b['in'], output_file=b['out'], is_pretest=False))
                order += 1; rows.append(ProblemTestCase(dataset=p, order=order, type='E', is_pretest=False))
            else:
                order += 1; rows.append(ProblemTestCase(dataset=p, order=order, type='C', input_file=c['in'], output_file=c['out'], points=c['points'], is_pretest=False))
        ProblemTestCase.objects.bulk_create(rows)
        tong_bai += 1; tong_dong += len(rows)
    print('bài:', tong_bai, '| dòng test:', tong_dong, '| bỏ qua:', bo_qua)
    if not GHI:
        transaction.set_rollback(True); print('CHẠY THỬ – đã hoàn tác')
if GHI:
    for p in Problem.objects.filter(cases__isnull=False).distinct():
        problem_data_storage.invalidate_problem_metadata(p)
    print('đã ghi, đã xoá cache metadata')
