#include <iostream>
#include <queue>
#include <string>
using namespace std;

const int MAXR = 1000;
const int MAXC = 1000;
const int INF = 1000000000;

struct Diem
{
    int hang;
    int cot;
};

int soHang, soCot;

char kho[MAXR][MAXC + 1];

Diem dsDiem[8];

int kcO[MAXR][MAXC];

int kcDiem[8][8];

int dp[128][8];

int dh[4] = { -1, 1, 0, 0 };
int dc[4] = { 0, 0, -1, 1 };

bool trongKho(int hang, int cot)
{
    return hang >= 0 &&
        hang < soHang &&
        cot >= 0 &&
        cot < soCot;
}

bool kiemTraDiem(Diem p)
{
    if (!trongKho(p.hang, p.cot))
        return false;

    if (kho[p.hang][p.cot] == '#')
        return false;

    return true;
}

void khoiTaoKC()
{
    for (int i = 0; i < soHang; i++)
    {
        for (int j = 0; j < soCot; j++)
        {
            kcO[i][j] = -1;
        }
    }
}

void timDuongBFS(Diem batDau)
{
    khoiTaoKC();

    queue<Diem> q;

    q.push(batDau);

    kcO[batDau.hang][batDau.cot] = 0;

    while (!q.empty())
    {
        Diem hienTai = q.front();
        q.pop();

        for (int i = 0; i < 4; i++)
        {
            int hangMoi = hienTai.hang + dh[i];
            int cotMoi = hienTai.cot + dc[i];

            if (!trongKho(hangMoi, cotMoi))
                continue;

            if (kho[hangMoi][cotMoi] == '#')
                continue;

            if (kcO[hangMoi][cotMoi] != -1)
                continue;

            kcO[hangMoi][cotMoi] =
                kcO[hienTai.hang][hienTai.cot] + 1;

            q.push({ hangMoi, cotMoi });
        }
    }
}

void taoBangKC(int k)
{
    for (int i = 0; i < k; i++)
    {
        timDuongBFS(dsDiem[i]);

        for (int j = 0; j < k; j++)
        {
            int h = dsDiem[j].hang;
            int c = dsDiem[j].cot;

            if (kcO[h][c] == -1)
                kcDiem[i][j] = INF;
            else
                kcDiem[i][j] = kcO[h][c];
        }
    }
}

int xuLy2Diem()
{
    if (kcDiem[0][1] == INF)
        return -1;

    return kcDiem[0][1];
}

void khoiTaoDP(int soDiemCanDi)
{
    int fullMask = 1 << soDiemCanDi;

    for (int mask = 0; mask < fullMask; mask++)
    {
        for (int i = 0; i < soDiemCanDi; i++)
        {
            dp[mask][i] = INF;
        }
    }
}

int xuLyNhieuDiem(int k)
{
    int soDiemCanDi = k - 1;

    int fullMask = 1 << soDiemCanDi;

    khoiTaoDP(soDiemCanDi);

    for (int i = 0; i < soDiemCanDi; i++)
    {
        if (kcDiem[0][i + 1] != INF)
        {
            dp[1 << i][i] =
                kcDiem[0][i + 1];
        }
    }

    for (int mask = 0; mask < fullMask; mask++)
    {
        for (int diemCuoi = 0;
            diemCuoi < soDiemCanDi;
            diemCuoi++)
        {
            if (dp[mask][diemCuoi] == INF)
                continue;

            for (int diemMoi = 0;
                diemMoi < soDiemCanDi;
                diemMoi++)
            {
                if (mask & (1 << diemMoi))
                    continue;

                if (kcDiem[diemCuoi + 1][diemMoi + 1] == INF)
                    continue;

                int maskMoi =
                    mask | (1 << diemMoi);

                int chiPhiMoi =
                    dp[mask][diemCuoi] +
                    kcDiem[diemCuoi + 1][diemMoi + 1];

                if (chiPhiMoi < dp[maskMoi][diemMoi])
                {
                    dp[maskMoi][diemMoi] =
                        chiPhiMoi;
                }
            }
        }
    }

    int ketQua = INF;

    for (int i = 0; i < soDiemCanDi; i++)
    {
        if (dp[fullMask - 1][i] < ketQua)
        {
            ketQua =
                dp[fullMask - 1][i];
        }
    }

    if (ketQua == INF)
        return -1;

    return ketQua;
}

bool nhapDanhSachDiem(int k)
{
    bool hopLe = true;

    for (int i = 0; i < k; i++)
    {
        cin >> dsDiem[i].hang
            >> dsDiem[i].cot;

        if (!kiemTraDiem(dsDiem[i]))
        {
            hopLe = false;
        }
    }

    return hopLe;
}

void xuLyTruyVan()
{
    int k;

    cin >> k;

    if (k < 2 || k > 8)
    {
        cout << "INVALID\n";
        return;
    }

    bool hopLe = nhapDanhSachDiem(k);

    if (!hopLe)
    {
        cout << "INVALID\n";
        return;
    }

    taoBangKC(k);

    int ketQua;

    if (k == 2)
    {
        ketQua = xuLy2Diem();
    }
    else
    {
        ketQua = xuLyNhieuDiem(k);
    }

    cout << ketQua << '\n';
}

void nhapKho()
{
    cin >> soHang >> soCot;

    for (int i = 0; i < soHang; i++)
    {
        cin >> kho[i];
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    nhapKho();

    int soTruyVan;

    cin >> soTruyVan;

    while (soTruyVan--)
    {
        xuLyTruyVan();
    }

    return 0;
}