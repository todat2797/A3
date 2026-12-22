#include "../include/NghiepVuXe.h"
#include <iostream>
#include <iomanip>

using namespace std;

const double GIA_VE_THANG = 200000;

NghiepVuXe::NghiepVuXe(BaiXe& bx) : baiXe(bx) {
}

// Dang ky the thang
bool NghiepVuXe::dangKyVeThang(unique_ptr<VeThang> the) {
    for (int i = 0; i < (int)baiXe.danhSachTheThang.size(); i++) {
        if (baiXe.danhSachTheThang[i]->getBienSo() == the->getBienSo()) {
            cout << "Bien so nay da dang ky ve thang!\n";
            return false;
        }
    }

    int ngay = the->getThoiDiemVao().getNgay();
    baiXe.doanhThuVeThang.push_back(make_pair(ngay, GIA_VE_THANG));
    baiXe.danhSachTheThang.push_back(move(the));

    cout << "Dang ky ve thang thanh cong!\n";
    return true;
}

// Cho xe vao bai
bool NghiepVuXe::xeVao(unique_ptr<Ve> ve) {
    if (ve == nullptr || ve->getXe() == nullptr) {
        cout << "Thong tin xe khong hop le!\n";
        return false;
    }

    for (int i = 0; i < (int)baiXe.danhSachVe.size(); i++) {
        if (baiXe.danhSachVe[i]->getBienSo() == ve->getBienSo()) {
            cout << "Xe nay dang o trong bai!\n";
            return false;
        }
    }

    int kichThuoc = ve->getXe()->kichThuocChiem();

    if (baiXe.soChoTrong() < kichThuoc) {
        cout << "Bai xe khong du cho!\n";
        return false;
    }

    string ma = baiXe.taoMaVe();
    ve->setMaVe(ma);

    int daDat = 0;
    for (int i = 0; i < (int)baiXe.danhSachCho.size(); i++) {
        if (baiXe.danhSachCho[i]->conTrong() && daDat < kichThuoc) {
            baiXe.danhSachCho[i]->datCho(ma);
            daDat++;
        }
    }

    cout << "Xe vao bai thanh cong!\n";
    cout << "Ma ve: " << ma << "\n";
    cout << "Bien so: " << ve->getBienSo() << "\n";
    cout << "So o chiem: " << kichThuoc << "\n";

    baiXe.danhSachVe.push_back(move(ve));
    baiXe.demMaVe++;

    return true;
}

// Cho xe ra va tinh phi
bool NghiepVuXe::xeRa(const string& maVe, ThoiDiem thoiDiemRa) {
    for (int i = 0; i < (int)baiXe.danhSachVe.size(); i++) {
        if (baiXe.danhSachVe[i]->getMaVe() == maVe) {
            Ve* ve = baiXe.danhSachVe[i].get();
            ThoiDiem vao = ve->getThoiDiemVao();

            if (thoiDiemRa < vao) {
                cout << "Thoi diem ra phai sau thoi diem vao!\n";
                return false;
            }

            long long soPhut = thoiDiemRa - vao;
            double tien = ve->tinhPhi(*baiXe.bangGia, soPhut);
            int soCho = ve->getXe()->kichThuocChiem();

            for (int j = 0; j < (int)baiXe.danhSachCho.size(); j++) {
                if (baiXe.danhSachCho[j]->getMaVe() == maVe) {
                    baiXe.danhSachCho[j]->giaiPhong();
                }
            }

            baiXe.lichSu.push_back(PhienGui(vao, thoiDiemRa, soCho, tien));

            cout << "\n===== HOA DON GUI XE =====\n";
            cout << "Ma ve: " << maVe << "\n";
            cout << "Bien so: " << ve->getBienSo() << "\n";
            cout << "Thoi gian gui: " << soPhut / 60 << " gio "
                 << soPhut % 60 << " phut\n";
            cout << "Bang gia: " << ve->getTenBangGiaLucVao() << "\n";
            cout << "So tien: " << fixed << setprecision(0) << tien << " dong\n";
            cout << "Xe da ra khoi bai!\n";

            baiXe.danhSachVe.erase(baiXe.danhSachVe.begin() + i);
            return true;
        }
    }

    cout << "Khong tim thay ma ve!\n";
    return false;
}
