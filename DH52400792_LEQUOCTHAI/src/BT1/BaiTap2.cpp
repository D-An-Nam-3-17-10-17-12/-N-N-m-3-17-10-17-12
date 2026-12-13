//Bài 2 – Nhập/xuất kho theo FIFO

#include <iostream>
#include <string>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <sstream>
#include <vector>

using namespace std;

// Cau truc luu thong tin mot lo hang
struct LoHang
{
    string lot;
    long long qty;
};

// Cau truc quan ly kho hang
struct KhoHang
{
    queue<LoHang> cacLo;
    long long tongTon = 0;
};

// Ham kiem tra chuoi co phai so nguyen duong hop le
bool kiemTraSo(string s, long long& so)
{
    if (s.empty())
        return false;

    so = 0;

    for (char c : s)
    {
        if (c < '0' || c > '9')
            return false;

        int chuSo = c - '0';

        if (so > (1000000000LL - chuSo) / 10)
            return false;

        so = so * 10 + chuSo;
    }

    return so >= 1 && so <= 1000000000LL;
}

// Ham kiem tra ma hop le
bool kiemTraMa(string ma)
{
    return !ma.empty() && ma.length() <= 20;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int Q;
    cin >> Q;

    if (cin.fail() || Q < 1 || Q > 100000)
        return 0;

    cin.ignore();

    // Luu kho theo tung SKU
    unordered_map<string, KhoHang> kho;

    // Luu tat ca ma lo da tung duoc su dung
    unordered_set<string> danhSachMaLo;

    // Xu ly Q lenh
    for (int i = 0; i < Q; i++)
    {
        string dong;
        getline(cin, dong);

        stringstream ss(dong);

        vector<string> lenh;
        string tu;

        while (ss >> tu)
        {
            lenh.push_back(tu);
        }

        // Neu dong rong
        if (lenh.empty())
        {
            cout << "INVALID\n";
            continue;
        }

        // LENH IMPORT
        if (lenh[0] == "IMPORT")
        {
            if (lenh.size() != 4)
            {
                cout << "INVALID\n";
                continue;
            }

            string sku = lenh[1];
            string lot = lenh[2];
            long long qty;

            if (!kiemTraMa(sku) ||
                !kiemTraMa(lot) ||
                !kiemTraSo(lenh[3], qty))
            {
                cout << "INVALID\n";
                continue;
            }

            // Kiem tra ma lo trung
            if (danhSachMaLo.count(lot))
            {
                cout << "DUPLICATE_LOT\n";
                continue;
            }

            // Them lo hang vao cuoi queue
            kho[sku].cacLo.push({ lot, qty });

            // Cap nhat tong ton kho
            kho[sku].tongTon += qty;

            // Danh dau ma lo da su dung
            danhSachMaLo.insert(lot);

            cout << "OK\n";
        }

        // LENH EXPORT
        else if (lenh[0] == "EXPORT")
        {
            if (lenh.size() != 3)
            {
                cout << "INVALID\n";
                continue;
            }

            string sku = lenh[1];
            long long qty;

            if (!kiemTraMa(sku) ||
                !kiemTraSo(lenh[2], qty))
            {
                cout << "INVALID\n";
                continue;
            }

            // Kiem tra SKU co ton tai khong
            if (kho.find(sku) == kho.end())
            {
                cout << "NOT_ENOUGH 0\n";
                continue;
            }

            KhoHang& hang = kho[sku];

            // Kiem tra du so luong xuat
            if (hang.tongTon < qty)
            {
                cout << "NOT_ENOUGH "
                    << hang.tongTon << "\n";
                continue;
            }

            // Xuat hang theo FIFO
            bool dauTien = true;

            while (qty > 0)
            {
                LoHang& lo = hang.cacLo.front();

                long long lay = min(qty, lo.qty);

                if (!dauTien)
                    cout << " ";

                cout << lo.lot << ":" << lay;

                dauTien = false;

                // Cap nhat so luong
                lo.qty -= lay;
                qty -= lay;
                hang.tongTon -= lay;

                // Neu lo da het thi xoa khoi queue
                if (lo.qty == 0)
                {
                    hang.cacLo.pop();
                }
            }

            cout << "\n";
        }

        // LENH STOCK
        else if (lenh[0] == "STOCK")
        {
            if (lenh.size() != 2)
            {
                cout << "INVALID\n";
                continue;
            }

            string sku = lenh[1];

            if (!kiemTraMa(sku))
            {
                cout << "INVALID\n";
                continue;
            }

            // Hien thi tong ton kho
            if (kho.find(sku) == kho.end())
            {
                cout << "0\n";
            }
            else
            {
                cout << kho[sku].tongTon << "\n";
            }
        }

        // Lenh khong hop le
        else
        {
            cout << "INVALID\n";
        }
    }

    return 0;
}
