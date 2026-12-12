#include <iostream>
#include <string>
#include <queue>
#include <unordered_set>
#include <sstream>

using namespace std;

struct DonHang
{
    string maDon;
    long long mucUuTien;
    long long thuTuDen;
};

struct SoSanh
{
    bool operator()(const DonHang& a,
        const DonHang& b)
    {
        if (a.mucUuTien != b.mucUuTien)
        {
            return a.mucUuTien < b.mucUuTien;
        }

        return a.thuTuDen > b.thuTuDen;
    }
};

priority_queue<
    DonHang,
    vector<DonHang>,
    SoSanh
> hangDoi;

unordered_set<string> dsMaDon;

long long sttDon = 0;

bool kiemTraMa(string ma)
{
    return !ma.empty() &&
        ma.length() <= 20;
}

bool kiemTraUuTien(long long mucUuTien)
{
    return mucUuTien >= 1 &&
        mucUuTien <= 1000000000LL;
}

bool conDuLieu(stringstream& ss)
{
    string temp;
    return (ss >> temp) ? true : false;
}

void themDon(string maDon,
    long long mucUuTien)
{
    if (!kiemTraMa(maDon) ||
        !kiemTraUuTien(mucUuTien))
    {
        cout << "INVALID\n";
        return;
    }

    if (dsMaDon.count(maDon))
    {
        cout << "DUPLICATE\n";
        return;
    }

    DonHang don;

    don.maDon = maDon;
    don.mucUuTien = mucUuTien;
    don.thuTuDen = sttDon++;

    hangDoi.push(don);

    dsMaDon.insert(maDon);

    cout << "OK\n";
}

void xuLyDonKeTiep()
{
    if (hangDoi.empty())
    {
        cout << "EMPTY\n";
        return;
    }

    DonHang don = hangDoi.top();
    hangDoi.pop();

    cout << don.maDon
        << " "
        << don.mucUuTien
        << "\n";
}

void xemDonUuTienNhat()
{
    if (hangDoi.empty())
    {
        cout << "EMPTY\n";
        return;
    }

    DonHang don = hangDoi.top();

    cout << don.maDon
        << " "
        << don.mucUuTien
        << "\n";
}

void xemSoLuongDon()
{
    cout << hangDoi.size()
        << "\n";
}

void xuLyLenhOrder(stringstream& ss)
{
    string maDon;
    long long mucUuTien;

    if (!(ss >> maDon >> mucUuTien))
    {
        cout << "INVALID\n";
        return;
    }

    if (conDuLieu(ss))
    {
        cout << "INVALID\n";
        return;
    }

    themDon(maDon, mucUuTien);
}

void xuLyLenhNext(stringstream& ss)
{
    if (conDuLieu(ss))
    {
        cout << "INVALID\n";
        return;
    }

    xuLyDonKeTiep();
}

void xuLyLenhPeek(stringstream& ss)
{
    if (conDuLieu(ss))
    {
        cout << "INVALID\n";
        return;
    }

    xemDonUuTienNhat();
}

void xuLyLenhSize(stringstream& ss)
{
    if (conDuLieu(ss))
    {
        cout << "INVALID\n";
        return;
    }

    xemSoLuongDon();
}

void xuLyLenh()
{
    string dongLenh;

    getline(cin, dongLenh);

    stringstream ss(dongLenh);

    string lenh;

    ss >> lenh;

    if (lenh == "ORDER")
    {
        xuLyLenhOrder(ss);
    }
    else if (lenh == "NEXT")
    {
        xuLyLenhNext(ss);
    }
    else if (lenh == "PEEK")
    {
        xuLyLenhPeek(ss);
    }
    else if (lenh == "SIZE")
    {
        xuLyLenhSize(ss);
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