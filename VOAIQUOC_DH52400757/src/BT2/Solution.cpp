
#include <iostream>
#include <string>
#include <sstream>
#include <deque>
#include <map>
#include <set>
#include <algorithm>
using namespace std;

struct LoHang {
    string maLo;
    long long soLuong;
};

struct SanPham {
    deque<LoHang> dsLo;
    long long tong = 0;
};

int main() {
    int q;
    cin >> q;
    cin.ignore();

    map<string, SanPham> kho;
    set<string> maLoDaDung;

    while (q--) {
        string dong;
        getline(cin, dong);

        stringstream ss(dong);
        string lenh, maSP, maLo, slStr;
        ss >> lenh;

        if (lenh == "IMPORT") {
            string extra;

            if (!(ss >> maSP >> maLo >> slStr) || (ss >> extra)) {
                cout << "INVALID\n";
                continue;
            }

            bool hopLe = true;

            if (maSP.size() > 20 || maLo.empty() ||
                maLo.size() > 20 || slStr.empty() ||
                slStr.size() > 10) {
                hopLe = false;
            }

            for (char c : slStr) {
                if (c < '0' || c > '9') {
                    hopLe = false;
                }
            }

            long long sl = 0;

            if (hopLe) {
                sl = stoll(slStr);

                if (sl < 1 || sl > 1000000000LL) {
                    hopLe = false;
                }
            }

            if (!hopLe) {
                cout << "INVALID\n";
            }
            else if (maLoDaDung.count(maLo)) {
                cout << "DUPLICATE_LOT\n";
            }
            else {
                maLoDaDung.insert(maLo);

                kho[maSP].dsLo.push_back({ maLo, sl });
                kho[maSP].tong += sl;

                cout << "OK\n";
            }
        }

        else if (lenh == "EXPORT") {
            string extra;

            if (!(ss >> maSP >> slStr) || (ss >> extra)) {
                cout << "INVALID\n";
                continue;
            }

            bool hopLe = true;

            if (maSP.size() > 20 || slStr.empty() ||
                slStr.size() > 10) {
                hopLe = false;
            }

            for (char c : slStr) {
                if (c < '0' || c > '9') {
                    hopLe = false;
                }
            }

            long long sl = 0;

            if (hopLe) {
                sl = stoll(slStr);

                if (sl < 1 || sl > 1000000000LL) {
                    hopLe = false;
                }
            }

            if (!hopLe) {
                cout << "INVALID\n";
                continue;
            }

            if (kho[maSP].tong < sl) {
                cout << "NOT_ENOUGH " << kho[maSP].tong << "\n";
                continue;
            }

            long long canXuat = sl;
            bool dauTien = true;

            while (canXuat > 0) {
                LoHang& lo = kho[maSP].dsLo.front();

                long long lay = min(lo.soLuong, canXuat);

                if (!dauTien) cout << " ";

                cout << lo.maLo << ":" << lay;

                dauTien = false;

                lo.soLuong -= lay;
                canXuat -= lay;

                if (lo.soLuong == 0) {
                    kho[maSP].dsLo.pop_front();
                }
            }

            kho[maSP].tong -= sl;

            cout << "\n";
        }

        else if (lenh == "STOCK") {
            string extra;

            if (!(ss >> maSP) || (ss >> extra) ||
                maSP.size() > 20) {
                cout << "INVALID\n";
                continue;
            }

            cout << kho[maSP].tong << "\n";
        }

        else {
            cout << "INVALID\n";
        }
    }

    return 0;
}
