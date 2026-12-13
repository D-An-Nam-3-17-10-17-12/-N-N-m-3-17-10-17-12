//Bài 3 – Xử lý đơn hàng theo mức ưu tiên

#include <iostream>
#include <string>
#include <queue>
#include <unordered_set>
#include <sstream>
#include <vector>

using namespace std;

// Cau truc luu thong tin don hang
struct DonHang
{
    string id;
    long long priority;
    long long thuTu;
};

// Ham so sanh do uu tien
struct SoSanh
{
    bool operator()(const DonHang& a, const DonHang& b) const
    {
        // Priority lon hon duoc xu ly truoc
        if (a.priority != b.priority)
            return a.priority < b.priority;

        // Neu bang priority, don den truoc duoc xu ly truoc
        return a.thuTu > b.thuTu;
    }
};

// Ham kiem tra priority hop le
bool kiemTraPriority(string s, long long& so)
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

// Ham kiem tra ma don hang
bool kiemTraID(string id)
{
    return !id.empty() && id.length() <= 20;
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

    // Priority Queue quan ly don hang
    priority_queue<DonHang, vector<DonHang>, SoSanh> hangDoi;

    // Luu cac ma don hang da tung duoc them
    unordered_set<string> danhSachID;

    // So thu tu cua don hang
    long long dem = 0;

    // Xu ly cac lenh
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

        if (lenh.empty())
        {
            cout << "INVALID\n";
            continue;
        }

        // LENH ORDER
        if (lenh[0] == "ORDER")
        {
            if (lenh.size() != 3)
            {
                cout << "INVALID\n";
                continue;
            }

            string id = lenh[1];
            long long priority;

            if (!kiemTraID(id) ||
                !kiemTraPriority(lenh[2], priority))
            {
                cout << "INVALID\n";
                continue;
            }

            // Kiem tra don hang trung
            if (danhSachID.count(id))
            {
                cout << "DUPLICATE\n";
                continue;
            }

            // Them don hang vao Priority Queue
            dem++;

            DonHang dh;
            dh.id = id;
            dh.priority = priority;
            dh.thuTu = dem;

            hangDoi.push(dh);

            // Danh dau ID da su dung
            danhSachID.insert(id);

            cout << "OK\n";
        }

        // LENH NEXT
        else if (lenh[0] == "NEXT")
        {
            if (lenh.size() != 1)
            {
                cout << "INVALID\n";
                continue;
            }

            if (hangDoi.empty())
            {
                cout << "EMPTY\n";
            }
            else
            {
                DonHang dh = hangDoi.top();

                cout << dh.id << " "
                    << dh.priority << "\n";

                // Lay don hang ra khoi hang doi
                hangDoi.pop();
            }
        }

        // LENH PEEK
        else if (lenh[0] == "PEEK")
        {
            if (lenh.size() != 1)
            {
                cout << "INVALID\n";
                continue;
            }

            if (hangDoi.empty())
            {
                cout << "EMPTY\n";
            }
            else
            {
                DonHang dh = hangDoi.top();

                // Chi xem, khong xoa don hang
                cout << dh.id << " "
                    << dh.priority << "\n";
            }
        }

        // LENH SIZE
        else if (lenh[0] == "SIZE")
        {
            if (lenh.size() != 1)
            {
                cout << "INVALID\n";
                continue;
            }

            cout << hangDoi.size() << "\n";
        }

        // Lenh khong hop le
        else
        {
            cout << "INVALID\n";
        }
    }

    return 0;
}
