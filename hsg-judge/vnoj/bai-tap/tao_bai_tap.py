# Tạo một đợt "bài tập về nhà" = kỳ thi VNOJ không giới hạn thời gian làm, chỉ nhóm học sinh thấy.
#
# Chạy trên máy chủ:
#   sudo -iu hsgj /srv/hsgj/venv/bin/python tao_bai_tap.py btt1 "Bài tập tuần 1 – Đề kiểm tra số 2" \
#       --bai CDIV:6 GIFT:6 GAME:8 --den "2026-12-18 23:59" --nhom "HSG Tin Phúc Thịnh" --gv gv_linhtl
#
# --bai    mã bài[:điểm] theo thứ tự hiển thị (mặc định 100 điểm/bài), có điểm từng test
# --tu     giờ mở (mặc định: bây giờ); --den giờ đóng – giờ Việt Nam, dạng "YYYY-MM-DD HH:MM"
# --nhom   chỉ thành viên tổ chức này thấy và làm được (bỏ trống: mọi người)
# --gv     giáo viên phụ trách (sửa được kỳ thi, xem bảng điểm)
# --thoi-gian  số phút làm bài tính từ lúc học sinh bấm Tham gia (kiểu đề kiểm tra); bỏ trống: không giới hạn
# Thể thức "ioi" (IOI cũ): điểm mỗi bài = lần nộp cao nhất, không phạt thời gian; không tính rating.
# (Không dùng "ioi16": thể thức đó tính theo subtask/batch, test không chia batch thì chỉ được điểm 1 test.)
# Chạy lại cùng mã: cập nhật tên, thời gian, danh sách bài.
import argparse
import os
import sys
from datetime import datetime, timedelta
from zoneinfo import ZoneInfo

sys.path.insert(0, '/srv/hsgj/site')
os.environ.setdefault('DJANGO_SETTINGS_MODULE', 'dmoj.settings')
import django  # noqa: E402

django.setup()

from django.utils import timezone  # noqa: E402

from judge.models import Contest, ContestProblem, Organization, Problem, Profile  # noqa: E402

VN = ZoneInfo('Asia/Ho_Chi_Minh')


def gio(s):
    return datetime.strptime(s, '%Y-%m-%d %H:%M').replace(tzinfo=VN)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('ma')
    ap.add_argument('ten')
    ap.add_argument('--bai', nargs='+', required=True)
    ap.add_argument('--tu', default='')
    ap.add_argument('--den', required=True)
    ap.add_argument('--nhom', default='')
    ap.add_argument('--gv', nargs='*', default=[])
    ap.add_argument('--thoi-gian', type=int, default=0)
    a = ap.parse_args()

    tu = gio(a.tu) if a.tu else timezone.now()
    den = gio(a.den)
    if den <= tu:
        sys.exit('Giờ đóng phải sau giờ mở')
    bai = []
    for x in a.bai:
        ma, _, diem = x.partition(':')
        p = Problem.objects.filter(code=ma.lower()).first()
        if p is None:
            sys.exit(f'Không có bài {ma}')
        bai.append((p, int(diem or 100)))
    org = Organization.objects.get(name=' '.join(a.nhom.split())) if a.nhom else None

    c, moi = Contest.objects.update_or_create(key=a.ma.lower(), defaults=dict(
        name=a.ten, start_time=tu, end_time=den, time_limit=timedelta(minutes=a.thoi_gian) if a.thoi_gian else None, is_visible=True, is_rated=False,
        format_name='ioi', is_organization_private=org is not None, organization=org,
        description=f'Mở từ {tu.astimezone(VN):%H:%M %d/%m/%Y} đến {den.astimezone(VN):%H:%M %d/%m/%Y}. '
                    + (f'Bấm **Tham gia** lúc nào cũng được trong khoảng này; từ lúc tham gia có **{a.thoi_gian} phút** '
                       f'làm bài (không vượt quá giờ đóng). ' if a.thoi_gian else
                       'Làm lúc nào cũng được trong khoảng này: bấm **Tham gia** rồi nộp bài. ')
                    + 'Điểm mỗi bài là lần nộp cao nhất.'))
    c.authors.set([Profile.objects.get(user__username=u) for u in a.gv])
    ContestProblem.objects.filter(contest=c).exclude(problem__in=[p for p, _ in bai]).delete()
    for i, (p, diem) in enumerate(bai, 1):
        ContestProblem.objects.update_or_create(contest=c, problem=p,
                                                defaults=dict(points=diem, partial=True, order=i))
    print(f'{"Tạo" if moi else "Cập nhật"} kỳ thi {c.key}: {c.name}')
    print(f'  {tu.astimezone(VN):%H:%M %d/%m/%Y} → {den.astimezone(VN):%H:%M %d/%m/%Y}, '
          f'{"chỉ nhóm " + org.name if org else "mọi người"}, giáo viên: {", ".join(a.gv) or "-"}'
          + (f', {a.thoi_gian} phút làm bài' if a.thoi_gian else ', không giới hạn thời gian làm'))
    print('  Bài: ' + ', '.join(f'{p.code.upper()} ({d} đ)' for p, d in bai))
    print(f'  Đường dẫn: /contest/{c.key}')


if __name__ == '__main__':
    main()
