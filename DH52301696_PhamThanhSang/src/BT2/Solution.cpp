#include <iostream>
#include <string>
#include <queue>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>
#include <sstream>

using namespace std;

struct LoHang
{
    string maLo;
    long long soLuong;
};

unordered_map<string, queue<LoHang>> kho;

unordered_map<string, long long> tonKho;

unordered_set<string> dsLoDaDung;

bool kiemTraMa(string ma)
{
    return !ma.empty() && ma.length() <= 20;
}

bool kiemTraSoLuong(long long soLuong)
{
    return soLuong >= 1 &&
        soLuong <= 1000000000LL;
}

bool conDuLieu(stringstream& ss)
{
    string temp;
    if (ss >> temp)
    {
        return true;
    }
    return false;
}

void nhapHang(string sku,
    string maLo,
    long long soLuong)
{
    if (!kiemTraMa(sku) ||
        !kiemTraMa(maLo) ||
        !kiemTraSoLuong(soLuong))
    {
        cout << "INVALID\n";
        return;
    }

    if (dsLoDaDung.count(maLo))
    {
        cout << "DUPLICATE_LOT\n";
        return;
    }

    kho[sku].push({ maLo, soLuong });

    tonKho[sku] += soLuong;

    dsLoDaDung.insert(maLo);

    cout << "OK\n";
}

void xuatHang(string sku,
    long long soLuong)
{
    if (!kiemTraMa(sku) ||
        !kiemTraSoLuong(soLuong))
    {
        cout << "INVALID\n";
        return;
    }

    if (tonKho[sku] < soLuong)
    {
        cout << "NOT_ENOUGH "
            << tonKho[sku]
            << "\n";
        return;
    }

    bool dauTien = true;

    while (soLuong > 0)
    {
        LoHang& loHienTai =
            kho[sku].front();

        long long layRa =
            min(soLuong,
                loHienTai.soLuong);

        if (!dauTien)
            cout << " ";

        cout << loHienTai.maLo
            << ":"
            << layRa;

        dauTien = false;

        loHienTai.soLuong -= layRa;
        soLuong -= layRa;

        tonKho[sku] -= layRa;

        if (loHienTai.soLuong == 0)
        {
            kho[sku].pop();
        }
    }

    cout << "\n";
}

void xemTonKho(string sku)
{
    if (!kiemTraMa(sku))
    {
        cout << "INVALID\n";
        return;
    }

    cout << tonKho[sku]
        << "\n";
}

void xuLyLenhNhap(stringstream& ss)
{
    string sku;
    string maLo;
    long long soLuong;

    if (!(ss >> sku >> maLo >> soLuong))
    {
        cout << "INVALID\n";
        return;
    }

    if (conDuLieu(ss))
    {
        cout << "INVALID\n";
        return;
    }

    nhapHang(
        sku,
        maLo,
        soLuong);
}

void xuLyLenhXuat(stringstream& ss)
{
    string sku;
    long long soLuong;

    if (!(ss >> sku >> soLuong))
    {
        cout << "INVALID\n";
        return;
    }

    if (conDuLieu(ss))
    {
        cout << "INVALID\n";
        return;
    }

    xuatHang(
        sku,
        soLuong);
}

void xuLyLenhTonKho(stringstream& ss)
{
    string sku;

    if (!(ss >> sku))
    {
        cout << "INVALID\n";
        return;
    }

    if (conDuLieu(ss))
    {
        cout << "INVALID\n";
        return;
    }

    xemTonKho(sku);
}

void xuLyLenh()
{
    string dongLenh;

    getline(cin, dongLenh);

    stringstream ss(dongLenh);

    string lenh;

    ss >> lenh;

    if (lenh == "IMPORT")
    {
        xuLyLenhNhap(ss);
    }
    else if (lenh == "EXPORT")
    {
        xuLyLenhXuat(ss);
    }
    else if (lenh == "STOCK")
    {
        xuLyLenhTonKho(ss);
    }
    else
    {
        cout << "INVALID\n";
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int soLenh;

    cin >> soLenh;
    cin.ignore();

    while (soLenh--)
    {
        xuLyLenh();
    }

    return 0;
}