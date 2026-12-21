#include <iostream>
#include <string>
#include <limits>

#include "include/ThoiDiem.h"
#include "include/BaiXe.h"
#include "include/NghiepVuXe.h"
#include "include/ThongKe.h"

using namespace std;

const double GIA_VE_THANG = 200000;

// Nhap so nguyen co kiem tra
int nhapSo(string thongBao, int min, int max) {
    int n;

    while (true) {
        cout << thongBao;
        cin >> n;

        if (cin.fail()) {
            cout << "Vui long nhap so!\n";
            cin.clear();
            cin.ignore(1000, '\n');
        }
        else if (n < min || n > max) {
            cout << "Gia tri khong hop le!\n";
        }
        else {
            cin.ignore(1000, '\n');
            return n;
        }
    }
}

// Nhap chuoi
string nhapChuoi(string thongBao) {
    string s;

    do {
        cout << thongBao;
        getline(cin, s);

        if (s.empty()) cout << "Khong duoc de trong!\n";
    } while (s.empty());

    return s;
}

// Nhap thoi diem
ThoiDiem nhapThoiDiem() {
    int ngay = nhapSo("Nhap ngay: ", 1, soNgayTrongThang);
    int gio = nhapSo("Nhap gio (0-23): ", 0, 23);
    int phut = nhapSo("Nhap phut (0-59): ", 0, 59);

    return ThoiDiem(ngay, gio, phut);
}

// Duyen: nghiep vu xe vao bai
void chucNangXeVao(BaiXe& baiXe, NghiepVuXe& nghiepVu) {
    cout << "\n===== XE VAO BAI =====\n";
    cout << "1. Xe may\n2. Xe dap dien\n3. O to\n";

    int loai = nhapSo("Chon loai xe: ", 1, 3);
    string bienSo = nhapChuoi("Nhap bien so: ");
    ThoiDiem vao = nhapThoiDiem();

    VeThang* the = baiXe.timTheThang(bienSo, vao.getNgay());

    unique_ptr<PhuongTien> xe =
        PhuongTienFactory::taoPhuongTien(loai, bienSo);

    if (the != NULL) {
        if (the->getLoaiXe() != loai) {
            cout << "Loai xe khong khop voi the thang!\n";
            return;
        }

        cout << "Xe su dung ve thang.\n";
        unique_ptr<Ve> ve(new VeThang("", bienSo, move(xe),
                                      vao, the->getNgayHetHan(), loai));
        nghiepVu.xeVao(move(ve));
    }
    else {
        unique_ptr<Ve> ve(new VeLuot("", bienSo, move(xe),
                                     vao, baiXe.getBangGiaHienTai()));
        nghiepVu.xeVao(move(ve));
    }
}

// Duyen: nghiep vu xe ra
void chucNangXeRa(NghiepVuXe& nghiepVu) {
    cout << "\n===== XE RA BAI =====\n";
    string maVe = nhapChuoi("Nhap ma ve: ");
    cout << "Nhap thoi diem xe ra:\n";
    ThoiDiem ra = nhapThoiDiem();

    nghiepVu.xeRa(maVe, ra);
}

// Duyen: dang ky ve thang
void chucNangDangKyVeThang(NghiepVuXe& nghiepVu) {
    cout << "\n===== DANG KY VE THANG =====\n";

    string bienSo = nhapChuoi("Nhap bien so: ");
    cout << "1. Xe may\n2. Xe dap dien\n3. O to\n";

    int loai = nhapSo("Chon loai xe: ", 1, 3);
    int ngay = nhapSo("Nhap ngay bat dau: ", 1, soNgayTrongThang);

    unique_ptr<PhuongTien> xe =
        PhuongTienFactory::taoPhuongTien(loai, bienSo);

    unique_ptr<VeThang> the(new VeThang(
        "THE-" + bienSo, bienSo, move(xe),
        ThoiDiem(ngay, 0, 0), soNgayTrongThang, loai
    ));

    if (nghiepVu.dangKyVeThang(move(the))) {
        cout << "Phi ve thang: " << GIA_VE_THANG << " dong\n";
    }
}

// Dat: doi bang gia
void chucNangDoiBangGia(BaiXe& baiXe) {
    cout << "\n===== DOI BANG GIA =====\n";
    cout << "1. Theo gio\n2. Theo luot\n3. Bac thang\n";

    int loai = nhapSo("Lua chon: ", 1, 3);
    int gia1 = nhapSo("Nhap gia: ", 1, 10000000);
    int gia2 = 0;

    if (loai == 3) {
        gia2 = nhapSo("Nhap gia gio tiep theo: ", 1, 10000000);
    }

    baiXe.doiBangGia(loai, gia1, gia2);
}

// Hien thi menu
void hienThiMenu() {
    cout << "\n===== QUAN LY BAI XE =====\n";
    cout << "1. Xe vao bai\n";
    cout << "2. Xe ra va tinh phi\n";
    cout << "3. Dang ky ve thang\n";
    cout << "4. Xem so do cho do\n";
    cout << "5. Doi bang gia\n";
    cout << "6. Thong ke doanh thu\n";
    cout << "0. Thoat\n";
}

int main() {
    cout << "===== THIET LAP THOI GIAN =====\n";
    thangHienTai = nhapSo("Nhap thang: ", 1, 12);
    namHienTai = nhapSo("Nhap nam: ", 1900, 2100);
    soNgayTrongThang = tinhSoNgayTrongThang(thangHienTai, namHienTai);

    BaiXe baiXe(10);
    NghiepVuXe nghiepVu(baiXe);

    int chon;
    do {
        hienThiMenu();
        chon = nhapSo("Nhap lua chon: ", 0, 6);

        if (chon == 1) {
            chucNangXeVao(baiXe, nghiepVu);
        }
        else if (chon == 2) {
            chucNangXeRa(nghiepVu);
        }
        else if (chon == 3) {
            chucNangDangKyVeThang(nghiepVu);
        }
        else if (chon == 4) {
            baiXe.hienThiSoDo();
        }
        else if (chon == 5) {
            chucNangDoiBangGia(baiXe);
        }
        else if (chon == 6) {
            int ngay = nhapSo("Nhap ngay can thong ke: ", 1, soNgayTrongThang);
            ThongKe::thongKe(baiXe, ngay);
        }
        else {
            cout << "Da thoat chuong trinh!\n";
        }
    } while (chon != 0);

    return 0;
}
