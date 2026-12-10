# Tạo tài khoản giáo viên: thêm/sửa bài, tạo kỳ thi, xem bài nộp và kết quả của học sinh.
#
# Chạy trên máy chủ:
#   sudo -iu hsgj /srv/hsgj/venv/bin/python tao_giao_vien.py gv_linhtl "Trần Thị Linh" --nhom "HSG Tin Phúc Thịnh"
#
# - Tạo/cập nhật nhóm quyền "Giáo viên" (danh sách QUYEN bên dưới) – chạy lại để cập nhật quyền cho mọi giáo viên.
# - Tạo tài khoản (is_staff để vào /admin/), gán nhóm quyền, mật khẩu ngẫu nhiên in ra màn hình.
#   Tài khoản đã có: chỉ cập nhật quyền/nhóm, không đổi mật khẩu (thêm --doi-mat-khau để đặt mật khẩu mới).
#   --mat-khau 'Xyz@123': đặt đúng mật khẩu này thay cho mật khẩu ngẫu nhiên (cả với tài khoản đã có).
# - --nhom: giáo viên là thành viên và quản trị của tổ chức (nhóm học sinh) đó.
# Giáo viên KHÔNG có quyền quản trị hệ thống (superuser): không sửa người dùng khác, máy chấm, ngôn ngữ, cấu hình.
import argparse
import os
import re
import secrets
import sys
import unicodedata

sys.path.insert(0, '/srv/hsgj/site')
os.environ.setdefault('DJANGO_SETTINGS_MODULE', 'dmoj.settings')
import django  # noqa: E402

django.setup()

from django.conf import settings  # noqa: E402
from django.contrib.auth.models import Group, Permission, User  # noqa: E402

from judge.models import Language, Organization, Profile  # noqa: E402

QUYEN = [
    # Bài tập: tạo, sửa mọi bài (kể cả 94 bài đã nạp), ẩn/hiện, nhân bản, tải test, xem bài ẩn
    'add_problem', 'change_problem', 'view_problem', 'edit_own_problem', 'edit_all_problem', 'edit_public_problem',
    'see_private_problem', 'change_public_visibility', 'clone_problem', 'edit_type_group_all_problem',
    'see_organization_problem', 'upload_file_statement', 'can_upload_image', 'high_problem_timelimit',
    'add_languagelimit', 'change_languagelimit', 'delete_languagelimit', 'view_languagelimit',
    'add_problemtranslation', 'change_problemtranslation', 'delete_problemtranslation', 'view_problemtranslation',
    'add_problemclarification', 'change_problemclarification', 'delete_problemclarification',
    'view_problemclarification',
    'view_problemgroup', 'view_problemtype',
    # Lời giải (editorial)
    'add_solution', 'change_solution', 'view_solution', 'see_private_solution',
    # Kỳ thi: tạo, sửa mọi kỳ thi, xem kỳ thi ẩn, bảng điểm, thí sinh
    'add_contest', 'change_contest', 'view_contest', 'edit_own_contest', 'edit_all_contest', 'see_private_contest',
    'clone_contest', 'change_contest_visibility', 'long_contest_duration',
    'add_contestproblem', 'change_contestproblem', 'delete_contestproblem', 'view_contestproblem',
    'view_contestparticipation', 'change_contestparticipation',
    # Bài nộp: xem mọi bài nộp (kể cả mã nguồn), chấm lại, dừng chấm
    'view_submission', 'view_all_submission', 'rejudge_submission', 'abort_any_submission',
    # Học sinh: xem hồ sơ; quản trị nhóm (tổ chức) của mình
    'view_profile', 'view_organization',
]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('ten_dang_nhap')
    ap.add_argument('ho_ten')
    ap.add_argument('--nhom', action='append', default=[])
    ap.add_argument('--doi-mat-khau', action='store_true')
    ap.add_argument('--mat-khau', default='')
    a = ap.parse_args()
    if not re.fullmatch(r'[A-Za-z0-9_]{1,30}', a.ten_dang_nhap):
        sys.exit('Tên đăng nhập chỉ được chữ không dấu, số, _ và tối đa 30 ký tự')

    g, _ = Group.objects.get_or_create(name='Giáo viên')
    perms = list(Permission.objects.filter(content_type__app_label='judge', codename__in=QUYEN))
    thieu = sorted(set(QUYEN) - {p.codename for p in perms})
    g.permissions.set(perms)
    print(f'Nhóm quyền "Giáo viên": {len(perms)} quyền' + (f' (không có trong bản VNOJ này: {thieu})' if thieu else ''))

    u = User.objects.filter(username=a.ten_dang_nhap).first()
    mk = None
    if a.mat_khau:
        mk = a.mat_khau
    elif u is None or a.doi_mat_khau:
        mk = ''.join(secrets.choice('abcdefghkmnpqrstuvwxyz23456789') for _ in range(10))
    if u is None:
        u = User(username=a.ten_dang_nhap)
    u.first_name = ' '.join(a.ho_ten.split())
    u.is_staff = True
    u.is_active = True
    if mk:
        u.set_password(mk)
    u.save()
    u.groups.add(g)
    p, _ = Profile.objects.get_or_create(
        user=u, defaults={'language': Language.objects.get(key=settings.DEFAULT_USER_LANGUAGE)})

    for ten in a.nhom:
        ten = ' '.join(ten.split())
        nfd = unicodedata.normalize('NFD', ten.replace('đ', 'd').replace('Đ', 'D'))
        slug = re.sub(r'[^a-z0-9]+', '-', ''.join(c for c in nfd if unicodedata.category(c) != 'Mn').lower()).strip('-')
        org, moi = Organization.objects.get_or_create(
            slug=slug, defaults=dict(name=ten, short_name=ten[:20], about=ten, is_open=False))
        p.organizations.add(org)
        org.admins.add(p)
        org.on_user_changes()
        print(f'{"Tạo" if moi else "Dùng"} nhóm {org.name} (/organization/{org.slug}): giáo viên là thành viên + quản trị')

    print(f'Tài khoản: {u.username} – {u.first_name}')
    print(f'Mật khẩu: {mk}' if mk else 'Mật khẩu: (giữ nguyên)')


if __name__ == '__main__':
    main()
