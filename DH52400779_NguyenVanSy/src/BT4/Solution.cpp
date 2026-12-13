// Bai 4: Tra cuu danh ba bang B-Tree (moi nut chua toi da 20 so)
// Y tuong: moi nut luu mot mang cac so da sap xep. Doc mot nut = 1 buoc.
// Chen so moi vao la; neu la bi tran (qua 20 so) thi tach doi tai so o giua,
// so o giua duoc day len nut cha. Cay luon can bang (moi la cung do sau).
#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

const int MAX_KEYS = 20;  

struct Nut {
    vector<long long> keys;  
    vector<Nut*> kids;      
    bool laNutLa() const { return kids.empty(); }
};


bool chen(Nut* n, long long x, long long& giua, Nut*& phai) {
    int pos = lower_bound(n->keys.begin(), n->keys.end(), x) - n->keys.begin();
    if (pos < (int)n->keys.size() && n->keys[pos] == x) return false;  
    if (n->laNutLa()) {
        n->keys.insert(n->keys.begin() + pos, x);
    }
    else {
        long long m;
        Nut* r;
        if (chen(n->kids[pos], x, m, r)) { 
            n->keys.insert(n->keys.begin() + pos, m);
            n->kids.insert(n->kids.begin() + pos + 1, r);
        }
    }

    if ((int)n->keys.size() > MAX_KEYS) { 
        int mid = n->keys.size() / 2;
        giua = n->keys[mid];
        phai = new Nut();
        phai->keys.assign(n->keys.begin() + mid + 1, n->keys.end());
        if (!n->laNutLa()) {
            phai->kids.assign(n->kids.begin() + mid + 1, n->kids.end());
            n->kids.resize(mid + 1);
        }
        n->keys.resize(mid);
        return true;
    }
    return false;
}

Nut* goc = nullptr;

void themSo(long long x) {
    if (goc == nullptr) goc = new Nut();
    long long giua;
    Nut* phai;
    if (chen(goc, x, giua, phai)) {  
        Nut* gocMoi = new Nut();
        gocMoi->keys.push_back(giua);
        gocMoi->kids.push_back(goc);
        gocMoi->kids.push_back(phai);
        goc = gocMoi;
    }
}


int timKiem(long long x) {
    int buoc = 0;
    Nut* n = goc;
    while (n != nullptr) {
        buoc++;  
        int pos = lower_bound(n->keys.begin(), n->keys.end(), x) - n->keys.begin();
        if (pos < (int)n->keys.size() && n->keys[pos] == x) return buoc;
        if (n->laNutLa()) return -buoc;  
        n = n->kids[pos];
    }
    return 0;
}

void giaiPhong(Nut* n) {
    if (n == nullptr) return;
    for (Nut* k : n->kids) giaiPhong(k);
    delete n;
}


string docDong() {
    string s;
    getline(cin, s);
    while (!s.empty() && (s.back() == '\r' || s.back() == '\n')) s.pop_back();
    return s;
}


bool hopLe(const string& s) {
    if (s.size() != 12) return false;
    for (char c : s)
        if (c < '0' || c > '9') return false;
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    docDong(); 
    int N = stoi(docDong());
    for (int i = 0; i < N; i++) {
        string s = docDong();
        if (hopLe(s)) themSo(stoll(s));  
    }
    int Q = stoi(docDong());

    string out;
    for (int i = 0; i < Q; i++) {
        string s = docDong();
        if (!hopLe(s)) out += "INVALID\n";
        else out += to_string(timKiem(stoll(s))) + "\n";
    }
    cout << out;
    giaiPhong(goc);
    return 0;
}
