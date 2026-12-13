#include <bits/stdc++.h>
using namespace std;

struct DonHang {
    long long douutien;
    long long thutuden;
    string ma;
};

struct SoSanh {
    bool operator()(const DonHang& a, const DonHang& b) const {
        if (a.douutien != b.douutien) {
            return a.douutien < b.douutien;
        }
        return a.thutuden > b.thutuden;
    }
};

static bool docdouutien(const string& s, long long& ketqua) {
    if (s.empty() || s.size() > 10) {
        return false;
    }
    for (char c : s) {
        if (!isdigit((unsigned char)c)) {
            return false;
        }
    }
    long long v = stoll(s);
    if (v < 1 || v > 1000000000LL) {
        return false;
    }
    ketqua = v;
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string dong;
    if (!getline(cin, dong)) {
        return 0;
    }
    int Q = atoi(dong.c_str());

    priority_queue<DonHang, vector<DonHang>, SoSanh> hangdoi;
    unordered_set<string> dathem;
    long long bodem = 0;

    for (int i = 0; i < Q; i++) {
        if (!getline(cin, dong)) {
            break;
        }

        vector<string> tu;
        {
            istringstream ss(dong);
            string t;
            while (ss >> t) {
                tu.push_back(t);
            }
        }

        if (tu.empty()) {
            cout << "INVALID\n";
            continue;
        }

        const string& lenh = tu[0];

        if (lenh == "ORDER") {
            if (tu.size() != 3) {
                cout << "INVALID\n";
                continue;
            }
            const string& ma = tu[1];
            long long douutien;
            if (ma.size() > 20 || !docdouutien(tu[2], douutien)) {
                cout << "INVALID\n";
                continue;
            }
            if (dathem.count(ma)) {
                cout << "DUPLICATE\n";
                continue;
            }
            dathem.insert(ma);
            hangdoi.push({douutien, bodem++, ma});
            cout << "OK\n";
        }
        else if (lenh == "NEXT") {
            if (tu.size() != 1) {
                cout << "INVALID\n";
                continue;
            }
            if (hangdoi.empty()) {
                cout << "EMPTY\n";
                continue;
            }
            DonHang dh = hangdoi.top();
            hangdoi.pop();
            cout << dh.ma << " " << dh.douutien << "\n";
        }
        else if (lenh == "PEEK") {
            if (tu.size() != 1) {
                cout << "INVALID\n";
                continue;
            }
            if (hangdoi.empty()) {
                cout << "EMPTY\n";
                continue;
            }
            const DonHang& dh = hangdoi.top();
            cout << dh.ma << " " << dh.douutien << "\n";
        }
        else if (lenh == "SIZE") {
            if (tu.size() != 1) {
                cout << "INVALID\n";
                continue;
            }
            cout << hangdoi.size() << "\n";
        }
        else {
            cout << "INVALID\n";
        }
    }
    return 0;
}