#include <iostream>
#include <vector>
#include <string>
using namespace std;

const int max_so = 20;

struct Nut {
    vector<long long> so;
    vector<Nut*> con;
};

Nut* goc = NULL;

bool chen(Nut* nut, long long x, long long& sogiua, Nut*& phai) {
    int i = 0;
    while (i < (int)nut->so.size() && nut->so[i] < x) i++;

    if (nut->con.empty()) {
        nut->so.insert(nut->so.begin() + i, x);
    }
    else {
        long long lenso;
        Nut* con_moi;
        if (chen(nut->con[i], x, lenso, con_moi)) {
            nut->so.insert(nut->so.begin() + i, lenso);
            nut->con.insert(nut->con.begin() + i + 1, con_moi);
        }
    }

    if ((int)nut->so.size() <= max_so) return false;

    int giua = nut->so.size() / 2;
    sogiua = nut->so[giua];
    phai = new Nut();

    phai->so.assign(nut->so.begin() + giua + 1, nut->so.end());

    if (!nut->con.empty()) {
        phai->con.assign(nut->con.begin() + giua + 1, nut->con.end());
        nut->con.resize(giua + 1);
    }

    nut->so.resize(giua);
    return true;
}

void them(long long x) {
    if (goc == NULL) goc = new Nut();

    long long sogiua;
    Nut* phai;

    if (chen(goc, x, sogiua, phai)) {
        Nut* gocmoi = new Nut();
        gocmoi->so.push_back(sogiua);
        gocmoi->con.push_back(goc);
        gocmoi->con.push_back(phai);
        goc = gocmoi;
    }
}

int timkiem(long long x) {
    int buoc = 0;
    Nut* nut = goc;

    while (nut != NULL) {
        buoc++;
        int i = 0;

        while (i < (int)nut->so.size() && nut->so[i] < x) i++;

        if (i < (int)nut->so.size() && nut->so[i] == x) return buoc;
        if (nut->con.empty()) break;

        nut = nut->con[i];
    }

    return -buoc;
}

bool laso12chuso(const string& s) {
    if (s.length() != 12) return false;

    for (int i = 0; i < 12; i++)
        if (s[i] < '0' || s[i] > '9') return false;

    return true;
}

int main() {
    string a, b;
    cin >> a >> b;

    int n;
    cin >> n;

    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        them(stoll(s));
    }

    int q;
    cin >> q;

    for (int i = 0; i < q; i++) {
        string s;
        cin >> s;

        if (!laso12chuso(s)) cout << "INVALID\n";
        else cout << timkiem(stoll(s)) << "\n";
    }

    return 0;
}
