#include <iostream>
#include <cstring>
#include <cstdlib>

using namespace std;

// Gioi han toi da so luong lenh va kich thuoc bang bam kiem tra ma don
const int TOI_DA_LENH = 100005;
const int KICH_THUOC_BANG_BAM = 200003;

// Sao chep chuoi an toan voi gioi han kich thuoc mang dich
void saoChepChuoi(char* dich, const char* nguon, int kichThuocDich) {
    if (dich == nullptr || kichThuocDich <= 0) return;
    int i = 0;
    if (nguon != nullptr) {
        while (i < kichThuocDich - 1 && nguon[i] != '\0') {
            dich[i] = nguon[i];
            i++;
        }
    }
    dich[i] = '\0';
}

// Kiem tra chuoi chi gom chu so 0-9 va nam trong khoang [1, 10^9]
bool laSoNguyenHopLe(const char* s) {
    if (s == nullptr || s[0] == '\0') return false;
    int len = (int)strlen(s);
    if (len > 10) return false; // Kich thuoc toi da phu hop gia tri < 2.147.483.647
    for (int i = 0; i < len; i++) {
        if (s[i] < '0' || s[i] > '9') return false;
    }
    long long giaTri = atoll(s);
    if (giaTri < 1 || giaTri > 1000000000LL) return false;
    return true;
}

// Kiem tra ma don hop le (1..20 ky tu)
bool laMaDonHopLe(const char* s) {
    if (s == nullptr) return false;
    int len = (int)strlen(s);
    return (len >= 1 && len <= 20);
}

// Nut luu ma don da tung xuat hien trong bang bam (kiem tra DUPLICATE)
struct NutMaDon {
    char maDon[25];
    NutMaDon* tiepTheo;
};

NutMaDon* bangMaDon[KICH_THUOC_BANG_BAM];

unsigned int bamChuoi(const char* s) {
    unsigned int hash = 5381;
    int c;
    while ((c = (unsigned char)*s++) != 0) {
        hash = ((hash << 5) + hash) + (unsigned int)c;
    }
    return hash % KICH_THUOC_BANG_BAM;
}

bool daTonTaiMaDon(const char* maDon) {
    unsigned int idx = bamChuoi(maDon);
    NutMaDon* cur = bangMaDon[idx];
    while (cur != nullptr) {
        if (strcmp(cur->maDon, maDon) == 0) return true;
        cur = cur->tiepTheo;
    }
    return false;
}

void themMaDonDaDung(const char* maDon) {
    unsigned int idx = bamChuoi(maDon);
    NutMaDon* nutMoi = new NutMaDon;
    saoChepChuoi(nutMoi->maDon, maDon, sizeof(nutMoi->maDon));
    nutMoi->tiepTheo = bangMaDon[idx];
    bangMaDon[idx] = nutMoi;
}

// Mot don hang dang cho trong Priority Queue (Max-Heap)
struct DonHang {
    char maDon[25];
    long long doUuTien;
    int thuTuDen; // So nho hon = den som hon
};

// So sanh: don A co uu tien cao hon don B hay khong
bool uuTienCaoHon(const DonHang& a, const DonHang& b) {
    if (a.doUuTien != b.doUuTien) {
        return a.doUuTien > b.doUuTien;
    }
    return a.thuTuDen < b.thuTuDen;
}

struct HangDoiUuTien {
    DonHang mang[TOI_DA_LENH];
    int kichThuoc;

    void khoiTao() {
        kichThuoc = 0;
    }

    bool rong() const {
        return kichThuoc == 0;
    }

    void doiCho(int i, int j) {
        DonHang tam = mang[i];
        mang[i] = mang[j];
        mang[j] = tam;
    }

    void dayLen(int chiSo) {
        while (chiSo > 0) {
            int cha = (chiSo - 1) / 2;
            if (uuTienCaoHon(mang[chiSo], mang[cha])) {
                doiCho(chiSo, cha);
                chiSo = cha;
            }
            else {
                break;
            }
        }
    }

    void dayXuong(int chiSo) {
        while (true) {
            int trai = 2 * chiSo + 1;
            int phai = 2 * chiSo + 2;
            int totNhat = chiSo;

            if (trai < kichThuoc && uuTienCaoHon(mang[trai], mang[totNhat])) {
                totNhat = trai;
            }
            if (phai < kichThuoc && uuTienCaoHon(mang[phai], mang[totNhat])) {
                totNhat = phai;
            }

            if (totNhat != chiSo) {
                doiCho(chiSo, totNhat);
                chiSo = totNhat;
            }
            else {
                break;
            }
        }
    }

    bool themDon(const char* maDon, long long doUuTien, int thuTuDen) {
        if (kichThuoc >= TOI_DA_LENH) return false;
        saoChepChuoi(mang[kichThuoc].maDon, maDon, sizeof(mang[kichThuoc].maDon));
        mang[kichThuoc].doUuTien = doUuTien;
        mang[kichThuoc].thuTuDen = thuTuDen;
        dayLen(kichThuoc);
        kichThuoc++;
        return true;
    }

    bool xemDau(DonHang& ketQua) const {
        if (rong()) return false;
        ketQua = mang[0];
        return true;
    }

    bool layDonTiepTheo(DonHang& ketQua) {
        if (rong()) return false;
        ketQua = mang[0];
        kichThuoc--;
        if (kichThuoc > 0) {
            mang[0] = mang[kichThuoc];
            dayXuong(0);
        }
        return true;
    }
};

// Tach cac token cach nhau boi khoang trang tren mot dong
int tachToken(const char* dong, char token[][128], int toiDaToken) {
    int dem = 0;
    int i = 0;
    int n = (int)strlen(dong);

    while (i < n && dem < toiDaToken) {
        while (i < n && (dong[i] == ' ' || dong[i] == '\t' || dong[i] == '\r' || dong[i] == '\n')) {
            i++;
        }
        if (i >= n) break;

        int k = 0;
        while (i < n && dong[i] != ' ' && dong[i] != '\t' && dong[i] != '\r' && dong[i] != '\n') {
            if (k < 127) {
                token[dem][k++] = dong[i];
            }
            i++;
        }
        token[dem][k] = '\0';
        dem++;
    }
    return dem;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    for (int i = 0; i < KICH_THUOC_BANG_BAM; i++) {
        bangMaDon[i] = nullptr;
    }

    static HangDoiUuTien hangDoi;
    hangDoi.khoiTao();

    char dong[512];
    if (!cin.getline(dong, sizeof(dong))) {
        return 0;
    }

    char tokenDau[4][128];
    int soTokenDau = tachToken(dong, tokenDau, 4);
    if (soTokenDau != 1 || !laSoNguyenHopLe(tokenDau[0])) {
        cout << "INVALID\n";
        return 0;
    }

    long long qLL = atoll(tokenDau[0]);
    if (qLL < 1 || qLL > TOI_DA_LENH) {
        cout << "INVALID\n";
        return 0;
    }
    int Q = (int)qLL;

    char cacToken[10][128];
    int boDemThuTu = 0;

    for (int i = 0; i < Q; i++) {
        if (!cin.getline(dong, sizeof(dong))) {
            break;
        }

        int soToken = tachToken(dong, cacToken, 10);
        if (soToken <= 0) {
            cout << "INVALID\n";
            continue;
        }

        const char* lenh = cacToken[0];

        if (strcmp(lenh, "ORDER") == 0) {
            // ORDER id priority -> dung 3 token
            if (soToken != 3 || !laMaDonHopLe(cacToken[1]) || !laSoNguyenHopLe(cacToken[2])) {
                cout << "INVALID\n";
                continue;
            }
            if (daTonTaiMaDon(cacToken[1])) {
                cout << "DUPLICATE\n";
                continue;
            }
            long long uuTien = atoll(cacToken[2]);
            themMaDonDaDung(cacToken[1]);
            hangDoi.themDon(cacToken[1], uuTien, boDemThuTu++);
            cout << "OK\n";

        }
        else if (strcmp(lenh, "NEXT") == 0) {
            // NEXT -> dung 1 token
            if (soToken != 1) {
                cout << "INVALID\n";
                continue;
            }
            DonHang don;
            if (hangDoi.layDonTiepTheo(don)) {
                cout << don.maDon << " " << don.doUuTien << "\n";
            }
            else {
                cout << "EMPTY\n";
            }

        }
        else if (strcmp(lenh, "PEEK") == 0) {
            // PEEK -> dung 1 token
            if (soToken != 1) {
                cout << "INVALID\n";
                continue;
            }
            DonHang don;
            if (hangDoi.xemDau(don)) {
                cout << don.maDon << " " << don.doUuTien << "\n";
            }
            else {
                cout << "EMPTY\n";
            }

        }
        else if (strcmp(lenh, "SIZE") == 0) {
            // SIZE -> dung 1 token
            if (soToken != 1) {
                cout << "INVALID\n";
                continue;
            }
            cout << hangDoi.kichThuoc << "\n";

        }
        else {
            cout << "INVALID\n";
        }
    }

    return 0;
}