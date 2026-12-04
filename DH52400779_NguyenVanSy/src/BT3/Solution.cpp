// Bai 3: Xu ly don hang theo muc uu tien
// Y tuong: dung Priority Queue (Heap). Don co uu tien cao hon duoc lay truoc;
// hai don cung uu tien thi don den truoc (so thu tu den nho hon) duoc lay truoc.
// Dung unordered_set luu moi ma don da tung them de phat hien DUPLICATE.
#include <iostream>
#include <queue>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>
using namespace std;

struct Don {
    string id;
    long long uuTien;  
    long long thuTu;  
};


struct SoSanh {
    bool operator()(const Don& a, const Don& b) const {
        if (a.uuTien != b.uuTien) return a.uuTien < b.uuTien;  
        return a.thuTu > b.thuTu;                               
    }
};

priority_queue<Don, vector<Don>, SoSanh> hang;  
unordered_set<string> daThem;                   
long long demDen = 0;                           

bool laSo(const string& s) {
    if (s.empty()) return false;
    for (char c : s)
        if (c < '0' || c > '9') return false;
    return true;
}

bool docUuTien(const string& s, long long& kq) {
    if (!laSo(s) || s.size() > 10) return false;
    kq = stoll(s);
    return kq >= 1 && kq <= 1000000000LL;
}


string xuLy(const string& dong) {
    istringstream ss(dong);
    vector<string> tu;
    string t;
    while (ss >> t) tu.push_back(t);
    if (tu.empty()) return "INVALID";

    const string& lenh = tu[0];

    if (lenh == "ORDER") {
        if (tu.size() != 3) return "INVALID";
        long long p;
        if (tu[1].size() > 20) return "INVALID";
        if (!docUuTien(tu[2], p)) return "INVALID";

        if (daThem.count(tu[1])) return "DUPLICATE";
        daThem.insert(tu[1]);
        hang.push({tu[1], p, demDen++});
        return "OK";
    }

    if (lenh == "NEXT") {
        if (tu.size() != 1) return "INVALID";
        if (hang.empty()) return "EMPTY";
        Don d = hang.top();
        hang.pop();
        return d.id + " " + to_string(d.uuTien);
    }

    if (lenh == "PEEK") {
        if (tu.size() != 1) return "INVALID";
        if (hang.empty()) return "EMPTY";
        const Don& d = hang.top();
        return d.id + " " + to_string(d.uuTien);
    }

    if (lenh == "SIZE") {
        if (tu.size() != 1) return "INVALID";
        return to_string(hang.size());
    }

    return "INVALID";  
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string dong;
    getline(cin, dong);
    int Q = stoi(dong);

    string out;
    for (int i = 0; i < Q; i++) {
        if (!getline(cin, dong)) dong = "";
        while (!dong.empty() && (dong.back() == '\r' || dong.back() == '\n')) dong.pop_back();
        out += xuLy(dong) + "\n";
    }
    cout << out;
    return 0;
}
