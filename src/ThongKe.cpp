#include "../include/ThongKe.h"
#include <iostream>
#include <iomanip>

using namespace std;

void ThongKe::thongKe(const BaiXe& baiXe, int ngay) {
    double doanhThu = 0;

    for (int i = 0; i < (int)baiXe.lichSu.size(); i++) {
        if (baiXe.lichSu[i].ra.getNgay() == ngay) {
            doanhThu += baiXe.lichSu[i].tien;
        }
    }

    for (int i = 0; i < (int)baiXe.doanhThuVeThang.size(); i++) {
        if (baiXe.doanhThuVeThang[i].first == ngay) {
            doanhThu += baiXe.doanhThuVeThang[i].second;
        }
    }

    cout << "\n===== THONG KE NGAY " << ngay << " =====\n";
    cout << "Doanh thu: " << fixed << setprecision(0)
         << doanhThu << " dong\n";

    cout << "\nMUC DO SU DUNG BAI XE THEO GIO\n";
    cout << "(Trung binh so o duoc su dung trong moi gio)\n";

    for (int gio = 0; gio < 24; gio++) {
        long long tongPhutO = 0;
        long long batDauGio = (long long)ngay * 1440 + gio * 60;
        long long ketThucGio = batDauGio + 60;

        for (int i = 0; i < (int)baiXe.lichSu.size(); i++) {
            const PhienGui& p = baiXe.lichSu[i];
            long long dau = p.vao.doiRaPhut();
            long long cuoi = p.ra.doiRaPhut();

            if (dau < batDauGio) dau = batDauGio;
            if (cuoi > ketThucGio) cuoi = ketThucGio;

            if (cuoi > dau) {
                tongPhutO += (cuoi - dau) * p.soCho;
            }
        }

        cout << setw(2) << setfill('0') << gio << ":00 - "
             << setw(2) << gio << ":59" << setfill(' ')
             << " | " << fixed << setprecision(2)
             << tongPhutO / 60.0 << " o\n";
    }
}
