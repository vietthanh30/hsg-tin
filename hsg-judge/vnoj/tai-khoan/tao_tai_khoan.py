# Tạo tài khoản học sinh từ danh sách họ tên (không cần email).
#
# Chạy trên máy chủ:
#   sudo -iu hsgj /srv/hsgj/venv/bin/python tao_tai_khoan.py <danh-sach.txt> --lop 9A [--ra matkhau-9a.csv]
#
# <danh-sach.txt>: mỗi dòng một họ tên (dòng trống bỏ qua). Hoặc file CSV (dấu , ; hoặc tab) có cột "ho_ten"
#   và tuỳ chọn cột "ten_dang_nhap": dòng nào điền thì dùng đúng tên đó, dòng để trống thì tự sinh.
#   Tên đăng nhập tự đặt: chỉ chữ không dấu, số, dấu _ ; tối đa 30 ký tự; không trùng nhau.
#   Kiểm tra toàn bộ danh sách trước – có lỗi thì báo và không tạo tài khoản nào.
# --lop 9A: tạo (nếu chưa có) tổ chức "Lớp 9A" và gán học sinh vào; tên đăng nhập có tiền tố "9a_".
# --nhom "HSG Tin Phúc Thịnh": gán vào tổ chức có tên tuỳ ý (tạo nếu chưa có), không thêm tiền tố tên đăng nhập.
# Tên đăng nhập: <lớp>_<tên><chữ cái đầu họ và đệm>, không dấu, ví dụ Nguyễn Văn An → 9a_annv;
# trùng thì thêm số: 9a_annv2.
# Kết quả: file CSV stt,ho_ten,ten_dang_nhap,mat_khau (quyền 600) để phát cho học sinh.
# --mat-khau '<mật khẩu>': mọi tài khoản MỚI dùng chung mật khẩu này thay cho mật khẩu ngẫu nhiên.
# Chạy lại với cùng danh sách (hoặc danh sách có thêm học sinh): người đã có được bỏ qua, không đổi mật khẩu.
# Hai bạn trùng họ tên trong một lớp: họ tên xuất hiện k lần trong danh sách thì có k tài khoản (annv, annv2).
import argparse
import csv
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
from django.contrib.auth.models import User  # noqa: E402
from django.db import transaction  # noqa: E402

from judge.models import Language, Organization, Profile  # noqa: E402

KY_TU = 'abcdefghkmnpqrstuvwxyz23456789'   # bỏ i, l, o, 0, 1 cho khỏi nhầm khi đọc


def khong_dau(s):
    s = s.replace('đ', 'd').replace('Đ', 'D')
    s = unicodedata.normalize('NFD', s)
    return ''.join(c for c in s if unicodedata.category(c) != 'Mn')


def ten_dang_nhap(ho_ten, tien_to):
    tu = re.sub(r'[^a-z ]', '', khong_dau(ho_ten).lower()).split()
    goc = tu[-1] + ''.join(t[0] for t in tu[:-1])
    goc = (tien_to + goc)[:28]
    ten, k = goc, 2
    while User.objects.filter(username=ten).exists():
        ten, k = f'{goc}{k}', k + 1
    return ten


def doc_danh_sach(duong_dan):
    """Trả về danh sách (họ tên, tên đăng nhập tự đặt hoặc '')."""
    with open(duong_dan, encoding='utf-8-sig') as f:
        dong = [d.rstrip('\r\n') for d in f if d.strip()]
    if dong and dong[0].strip().lower().startswith('ho_ten'):
        dau = max(',;\t', key=dong[0].count)
        rows = csv.DictReader(dong, delimiter=dau)
        rows.fieldnames = [c.strip().lower() for c in rows.fieldnames]
        ds = [(r['ho_ten'] or '', (r.get('ten_dang_nhap') or '').strip()) for r in rows]
    else:
        ds = [(d, '') for d in dong]
    return [(' '.join(h.split()), u) for h, u in ds if h.strip()]


def kiem_tra(ds):
    loi, gap = [], {}
    for stt, (ho_ten, u) in enumerate(ds, 1):
        if not u:
            continue
        if not re.fullmatch(r'[A-Za-z0-9_]{1,30}', u):
            loi.append(f'dòng {stt} ({ho_ten}): tên đăng nhập "{u}" chỉ được chữ không dấu, số, _ và tối đa 30 ký tự')
        if u.lower() in gap:
            loi.append(f'dòng {stt} ({ho_ten}): "{u}" trùng với dòng {gap[u.lower()]}')
        gap.setdefault(u.lower(), stt)
        cu = User.objects.filter(username__iexact=u).first()
        if cu and cu.first_name != ho_ten:
            loi.append(f'dòng {stt} ({ho_ten}): "{u}" đã là tài khoản của "{cu.first_name}"')
    return loi


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('danh_sach')
    ap.add_argument('--lop', default='')
    ap.add_argument('--nhom', default='')
    ap.add_argument('--ra', default='')
    ap.add_argument('--mat-khau', default='')
    a = ap.parse_args()

    lop = a.lop.strip()
    tien_to = re.sub(r'[^a-z0-9]', '', khong_dau(lop).lower())
    tien_to = tien_to + '_' if tien_to else ''
    ds = doc_danh_sach(a.danh_sach)
    loi = kiem_tra(ds)
    if loi:
        print('Danh sách có lỗi, CHƯA tạo tài khoản nào:\n  ' + '\n  '.join(loi))
        sys.exit(1)
    org = None
    if lop:
        org, moi = Organization.objects.get_or_create(
            slug='lop-' + tien_to.rstrip('_'),
            defaults=dict(name=f'Lớp {lop}', short_name=lop[:20], about=f'Học sinh lớp {lop}', is_open=False))
        print(('Tạo' if moi else 'Dùng') + f' tổ chức: {org.name} (/organization/{org.slug})')
    nhom = ' '.join(a.nhom.split())
    if nhom:
        slug = re.sub(r'[^a-z0-9]+', '-', khong_dau(nhom).lower()).strip('-')
        org, moi = Organization.objects.get_or_create(
            slug=slug, defaults=dict(name=nhom, short_name=nhom[:20], about=nhom, is_open=False))
        print(('Tạo' if moi else 'Dùng') + f' tổ chức: {org.name} (/organization/{org.slug})')

    lang = Language.objects.get(key=settings.DEFAULT_USER_LANGUAGE)
    ra = a.ra or f'matkhau-{(org.slug if org else "") or "hocsinh"}.csv'
    old_umask = os.umask(0o077)
    f = open(ra, 'w', newline='', encoding='utf-8-sig')   # utf-8-sig: Excel đọc đúng tiếng Việt
    os.umask(old_umask)
    w = csv.writer(f)
    w.writerow(['stt', 'ho_ten', 'ten_dang_nhap', 'mat_khau'])
    tao = bo_qua = 0
    lan = {}
    for stt, (ho_ten, u_dat) in enumerate(ds, 1):
        if u_dat:
            cu = User.objects.filter(username__iexact=u_dat).first()
            if cu:
                if org:
                    cu.profile.organizations.add(org)
                w.writerow([stt, ho_ten, cu.username, '(đã có – không đổi)'])
                bo_qua += 1
                continue
        lan[ho_ten] = lan.get(ho_ten, 0) + 1      # lần thứ mấy họ tên này xuất hiện trong danh sách
        da_co = User.objects.filter(first_name=ho_ten, username__startswith=tien_to)
        if org:
            da_co = da_co.filter(profile__organizations=org)
        da_co = list(da_co.order_by('id'))
        if not u_dat and tien_to and len(da_co) >= lan[ho_ten]:
            u = da_co[lan[ho_ten] - 1]
            w.writerow([stt, ho_ten, u.username, '(đã có – không đổi)'])
            bo_qua += 1
            continue
        mk = a.mat_khau or ''.join(secrets.choice(KY_TU) for _ in range(8))
        with transaction.atomic():
            u = User(username=u_dat or ten_dang_nhap(ho_ten, tien_to), first_name=ho_ten, is_active=True)
            u.set_password(mk)
            u.save()
            p = Profile.objects.create(user=u, language=lang)
            if org:
                p.organizations.add(org)
        w.writerow([stt, ho_ten, u.username, mk])
        tao += 1
    f.close()
    if org:
        org.on_user_changes()
    print(f'Tạo mới {tao}, bỏ qua {bo_qua} (đã có). Mật khẩu: {os.path.abspath(ra)}')


if __name__ == '__main__':
    main()
