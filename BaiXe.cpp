#include "../include/BaiXe.h"
#include <iostream>
#include <iomanip>
#include <utility>

using namespace std;


// PhienGui
PhienGui::PhienGui(
    ThoiDiem v,
    ThoiDiem r,
    int s,
    double t
)
    : vao(v), ra(r), soCho(s), tien(t) {
}

// Khoi tao BaiXe
BaiXe::BaiXe(int soCho) : demMaVe(1) {
    for (int i = 1; i <= soCho; i++) {
        danhSachCho.push_back(
            unique_ptr<ChoDo>(new ChoDo(i))
        );
    }

    bangGia = make_shared<GiaTheoGio>();
}

BaiXe::~BaiXe() {
}

shared_ptr<const BangGia> BaiXe::getBangGiaHienTai() const {
    return bangGia;
}

// Tao ma ve
string BaiXe::taoMaVe() {
    string ma = "V";

    if (demMaVe < 10) {
        ma += "00";
    }
    else if (demMaVe < 100) {
        ma += "0";
    }

    ma += to_string(demMaVe);
    return ma;
}

// Dem so o trong
int BaiXe::soChoTrong() const {
    int dem = 0;

    for (const auto& cho : danhSachCho) {
        if (cho->conTrong()) {
            dem++;
        }
    }

    return dem;
}

// Tim the thang theo bien so va ngay
VeThang* BaiXe::timTheThang(
    const string& bs,
    int ngay
) {
    for (auto& the : danhSachTheThang) {
        if (the->getBienSo() == bs &&
            ngay >= the->getThoiDiemVao().getNgay() &&
            ngay <= the->getNgayHetHan()) {
            return the.get();
        }
    }

    return nullptr;
}

// Hien thi so do bai xe
void BaiXe::hienThiSoDo() const {
    cout << "\n===== SO DO BAI XE =====\n";

    for (int i = 0; i < (int)danhSachCho.size(); i++) {
        danhSachCho[i]->hienThi();

        if ((i + 1) % 5 == 0) {
            cout << "\n";
        }
    }

    cout << "\nO: Trong | X: Dang su dung\n";

    cout << "So cho trong: "
         << soChoTrong() << "/"
         << danhSachCho.size() << "\n";
}

// Thay doi bang gia
void BaiXe::doiBangGia(
    int loai,
    double gia1,
    double gia2
) {
    if (loai == 1) {
        bangGia = make_shared<GiaTheoGio>(gia1);
    }
    else if (loai == 2) {
        bangGia = make_shared<GiaTheoLuot>(gia1);
    }
    else if (loai == 3) {
        bangGia = make_shared<GiaBacThang>(gia1, gia2);
    }

    cout << "Da doi bang gia thanh: "
         << bangGia->tenBangGia() << "\n";
}

string BaiXe::getTenBangGia() const {
    return bangGia->tenBangGia();
}