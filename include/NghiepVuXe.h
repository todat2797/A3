#ifndef NGHIEPVUXE_H
#define NGHIEPVUXE_H

#include "BaiXe.h"

// Phan nghiep vu xe vao, xe ra va dang ky ve thang
class NghiepVuXe {
private:
    BaiXe& baiXe;

public:
    NghiepVuXe(BaiXe& bx);

    bool dangKyVeThang(unique_ptr<VeThang> the);
    bool xeVao(unique_ptr<Ve> ve);
    bool xeRa(const string& maVe, ThoiDiem thoiDiemRa);
};

#endif
