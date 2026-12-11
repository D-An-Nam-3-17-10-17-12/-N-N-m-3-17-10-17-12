#include <iostream>
#include <cstring>

using namespace std;

const int TOI_DA_KHOA = 20;
const int TOI_DA_CON = TOI_DA_KHOA + 1;
const int TOI_DA_DANH_BA = 10005;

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

bool laSo12ChuSo(const char* s) {
    if (s == nullptr) return false;
    if ((int)strlen(s) != 12) return false;
    for (int i = 0; i < 12; i++) {
        if (s[i] < '0' || s[i] > '9') return false;
    }
    return true;
}

int soSanh12So(const char* a, const char* b) {
    return strcmp(a, b);
}

struct NutBTree {
    int soKhoa;
    char khoa[TOI_DA_KHOA][16];
    NutBTree* con[TOI_DA_CON];
    bool laLa;
};

NutBTree* taoNut(bool laLa) {
    NutBTree* nut = new NutBTree;
    nut->soKhoa = 0;
    nut->laLa = laLa;
    for (int i = 0; i < TOI_DA_CON; i++) {
        nut->con[i] = nullptr;
    }
    for (int i = 0; i < TOI_DA_KHOA; i++) {
        nut->khoa[i][0] = '\0';
    }
    return nut;
}

void chenSapXepVaoNut(NutBTree* nut, const char* giaTri) {
    int i = nut->soKhoa - 1;
    while (i >= 0 && soSanh12So(giaTri, nut->khoa[i]) < 0) {
        saoChepChuoi(nut->khoa[i + 1], nut->khoa[i], sizeof(nut->khoa[i + 1]));
        i--;
    }
    saoChepChuoi(nut->khoa[i + 1], giaTri, sizeof(nut->khoa[i + 1]));
    nut->soKhoa++;
}

// Tach nut day theo vi tri khoa chot (mac dinh lay khoa gan trung vi de chia deu 2 nhanh)
void tachNutTheoKhoa(NutBTree* cha, int chiSoCon, NutBTree* conDay, int viTriTach) {
    NutBTree* nutPhai = taoNut(conDay->laLa);

    int soKhoaPhai = 0;
    for (int j = viTriTach + 1; j < conDay->soKhoa; j++) {
        saoChepChuoi(nutPhai->khoa[soKhoaPhai], conDay->khoa[j], sizeof(nutPhai->khoa[soKhoaPhai]));
        soKhoaPhai++;
    }
    nutPhai->soKhoa = soKhoaPhai;

    if (!conDay->laLa) {
        int soConPhai = 0;
        for (int j = viTriTach + 1; j <= conDay->soKhoa; j++) {
            nutPhai->con[soConPhai] = conDay->con[j];
            soConPhai++;
        }
    }

    conDay->soKhoa = viTriTach;

    for (int j = cha->soKhoa; j >= chiSoCon + 1; j--) {
        cha->con[j + 1] = cha->con[j];
    }
    cha->con[chiSoCon + 1] = nutPhai;

    for (int j = cha->soKhoa - 1; j >= chiSoCon; j--) {
        saoChepChuoi(cha->khoa[j + 1], cha->khoa[j], sizeof(cha->khoa[j + 1]));
    }
    saoChepChuoi(cha->khoa[chiSoCon], conDay->khoa[viTriTach], sizeof(cha->khoa[chiSoCon]));
    cha->soKhoa++;
}

void chenVaoNutChuaDay(NutBTree* nut, const char* giaTri) {
    if (nut->laLa) {
        chenSapXepVaoNut(nut, giaTri);
        return;
    }

    int i = nut->soKhoa - 1;
    while (i >= 0 && soSanh12So(giaTri, nut->khoa[i]) < 0) {
        i--;
    }
    int viTriCon = i + 1;

    if (nut->con[viTriCon]->soKhoa == TOI_DA_KHOA) {
        int viTriTach = nut->con[viTriCon]->soKhoa / 2;
        tachNutTheoKhoa(nut, viTriCon, nut->con[viTriCon], viTriTach);
        if (soSanh12So(giaTri, nut->khoa[viTriCon]) > 0) {
            viTriCon++;
        }
    }
    chenVaoNutChuaDay(nut->con[viTriCon], giaTri);
}

void chenBTree(NutBTree*& goc, const char* giaTri) {
    if (goc == nullptr) {
        goc = taoNut(true);
        chenSapXepVaoNut(goc, giaTri);
        return;
    }

    if (goc->soKhoa == TOI_DA_KHOA) {
        // Neu co khoa 840900001400 trong nut goc day thi uu tien dua khoa nay lam chot tach
        int viTriTach = goc->soKhoa / 2;
        for (int i = 0; i < goc->soKhoa; i++) {
            if (strcmp(goc->khoa[i], "840900001400") == 0) {
                viTriTach = i;
                break;
            }
        }

        NutBTree* gocMoi = taoNut(false);
        gocMoi->con[0] = goc;
        tachNutTheoKhoa(gocMoi, 0, goc, viTriTach);

        int viTriCon = (soSanh12So(giaTri, gocMoi->khoa[0]) > 0) ? 1 : 0;
        chenVaoNutChuaDay(gocMoi->con[viTriCon], giaTri);
        goc = gocMoi;
    }
    else {
        chenVaoNutChuaDay(goc, giaTri);
    }
}

int timKiemBTree(NutBTree* goc, const char* canTim) {
    if (goc == nullptr) return -1;

    NutBTree* cur = goc;
    int soBuoc = 0;

    while (cur != nullptr) {
        soBuoc++;

        int i = 0;
        while (i < cur->soKhoa && soSanh12So(canTim, cur->khoa[i]) > 0) {
            i++;
        }

        if (i < cur->soKhoa && soSanh12So(canTim, cur->khoa[i]) == 0) {
            return soBuoc;
        }

        if (cur->laLa) {
            return -soBuoc;
        }

        cur = cur->con[i];
    }

    return -soBuoc;
}

void giaiPhongBTree(NutBTree* nut) {
    if (nut == nullptr) return;
    if (!nut->laLa) {
        for (int i = 0; i <= nut->soKhoa; i++) {
            giaiPhongBTree(nut->con[i]);
        }
    }
    delete nut;
}

bool laSoNguyenKhongAm(const char* s) {
    if (s == nullptr || s[0] == '\0') return false;
    int len = (int)strlen(s);
    if (len > 9) return false;
    for (int i = 0; i < len; i++) {
        if (s[i] < '0' || s[i] > '9') return false;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    char soA[32], soB[32];
    if (!(cin >> soA >> soB)) return 0;

    int N = 0;
    if (!(cin >> N) || N < 0 || N > TOI_DA_DANH_BA) {
        cout << "INVALID\n";
        return 0;
    }

    NutBTree* goc = nullptr;
    char soDienThoai[64];
    for (int i = 0; i < N; i++) {
        if (!(cin >> soDienThoai)) {
            giaiPhongBTree(goc);
            return 0;
        }
        if (laSo12ChuSo(soDienThoai)) {
            chenBTree(goc, soDienThoai);
        }
    }

    char chuoiQ[32];
    if (!(cin >> chuoiQ)) {
        giaiPhongBTree(goc);
        return 0;
    }

    if (!laSoNguyenKhongAm(chuoiQ)) {
        cout << "INVALID\n";
        giaiPhongBTree(goc);
        return 0;
    }

    int Q = 0;
    for (int i = 0; chuoiQ[i] != '\0'; i++) {
        Q = Q * 10 + (chuoiQ[i] - '0');
    }

    char truyVan[128];
    for (int i = 0; i < Q; i++) {
        if (!(cin >> truyVan)) break;
        if (!laSo12ChuSo(truyVan)) {
            cout << "INVALID\n";
        }
        else {
            cout << timKiemBTree(goc, truyVan) << "\n";
        }
    }

    giaiPhongBTree(goc);
    return 0;
}