#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <unordered_set>
using namespace std;

struct DonHang {
    long long uuTien;
    long long thuTu;
    string ma;
};

struct Heap {
    vector<DonHang> a;

    bool rong() const {
        return a.empty();
    }

    int kichThuoc() const {
        return a.size();
    }

    bool lonHon(const DonHang& x, const DonHang& y) const {
        if (x.uuTien != y.uuTien)
            return x.uuTien > y.uuTien;

        return x.thuTu < y.thuTu;
    }

    void len(int i) {
        while (i > 0) {
            int cha = (i - 1) / 2;

            if (lonHon(a[i], a[cha])) {
                swap(a[i], a[cha]);
                i = cha;
            }
            else break;
        }
    }

    void xuong(int i) {
        int n = a.size();

        while (true) {
            int trai = 2 * i + 1;
            int phai = 2 * i + 2;
            int lon = i;

            if (trai < n && lonHon(a[trai], a[lon]))
                lon = trai;

            if (phai < n && lonHon(a[phai], a[lon]))
                lon = phai;

            if (lon == i) break;

            swap(a[i], a[lon]);
            i = lon;
        }
    }

    void them(const DonHang& x) {
        a.push_back(x);
        len(a.size() - 1);
    }

    const DonHang& dau() const {
        return a[0];
    }

    void xoa() {
        a[0] = a.back();
        a.pop_back();

        if (!a.empty())
            xuong(0);
    }
};

bool kiemTraUuTien(const string& s, long long& x) {
    if (s.empty() || s.size() > 10)
        return false;

    for (char c : s) {
        if (c < '0' || c > '9')
            return false;
    }

    x = stoll(s);

    return x >= 1 && x <= 1000000000;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int Q;
    cin >> Q;

    string dong;
    getline(cin, dong);  

    Heap pq;
    unordered_set<string> danhSach;
    long long dem = 0;

    for (int i = 0; i < Q; i++) {
        if (!getline(cin, dong)) break;

        stringstream ss(dong);
        vector<string> t;
        string s;

        while (ss >> s)
            t.push_back(s);

        if (t.empty()) {
            cout << "INVALID\n";
            continue;
        }

        const string& lenh = t[0];

        if (lenh == "ORDER") {
            long long uuTien;

            if (t.size() != 3 ||
                t[1].size() > 20 ||
                !kiemTraUuTien(t[2], uuTien)) {
                cout << "INVALID\n";
            }
            else if (danhSach.count(t[1])) {
                cout << "DUPLICATE\n";
            }
            else {
                danhSach.insert(t[1]);

                DonHang x;
                x.ma = t[1];
                x.uuTien = uuTien;
                x.thuTu = dem++;

                pq.them(x);

                cout << "OK\n";
            }
        }

        else if (lenh == "NEXT") {
            if (t.size() != 1)
                cout << "INVALID\n";

            else if (pq.rong())
                cout << "EMPTY\n";

            else {
                DonHang x = pq.dau();  
                pq.xoa();

                cout << x.ma << " " << x.uuTien << "\n";
            }
        }

        else if (lenh == "PEEK") {
            if (t.size() != 1)
                cout << "INVALID\n";

            else if (pq.rong())
                cout << "EMPTY\n";

            else {
                const DonHang& x = pq.dau();

                cout << x.ma << " " << x.uuTien << "\n";
            }
        }

        else if (lenh == "SIZE") {
            if (t.size() != 1)
                cout << "INVALID\n";

            else
                cout << pq.kichThuoc() << "\n";
        }

        else {
            cout << "INVALID\n";
        }
    }

    return 0;
}