
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <climits>
using namespace std;

const long long INF = LLONG_MAX / 4;

struct Kho {
    int R, C;
    vector<char> diDuoc;
};

struct KetQua {
    int trangThai;
    long long soBuoc;
    string duongDi;
};

bool doiSo(string s, long long& x) {
    if (s.empty()) return false;

    x = 0;
    for (char c : s) {
        if (c < '0' || c > '9') return false;
        x = x * 10 + c - '0';
    }
    return true;
}

bool docDong(istream& in, string& s) {
    while (getline(in, s)) {
        if (s.find_first_not_of(" \t\r\n") != string::npos) {
            return true;
        }
    }
    return false;
}

bool docKho(Kho& kho) {
    string s;
    if (!docDong(cin, s)) return false;

    stringstream ss(s);
    long long r, c;

    string a, b;
    if (!(ss >> a >> b)) return false;
    if (ss >> s) return false;

    if (!doiSo(a, r) || !doiSo(b, c)) return false;
    if (r < 1 || c < 1 || r * c > 1000000) return false;

    kho.R = r;
    kho.C = c;
    kho.diDuoc.assign(r * c, 0);

    for (int i = 0; i < kho.R; i++) {
        if (!docDong(cin, s)) return false;

        for (int j = 0; j < kho.C && j < (int)s.size(); j++) {
            if (s[j] == '.') {
                kho.diDuoc[i * kho.C + j] = 1;
            }
        }
    }

    return true;
}

bool docDiem(Kho& kho, string s, vector<int>& diem) {
    stringstream ss(s);
    vector<string> a;
    string x;

    while (ss >> x) a.push_back(x);

    long long k;
    if (a.empty() || !doiSo(a[0], k)) return false;
    if (k < 2 || k > 8) return false;
    if (a.size() != 1 + 2 * k) return false;

    for (int i = 0; i < k; i++) {
        long long r, c;

        if (!doiSo(a[1 + 2 * i], r)) return false;
        if (!doiSo(a[2 + 2 * i], c)) return false;

        if (r < 0 || r >= kho.R) return false;
        if (c < 0 || c >= kho.C) return false;

        int id = r * kho.C + c;

        if (!kho.diDuoc[id]) return false;

        diem.push_back(id);
    }

    return true;
}

void bfs(Kho& kho, int start, vector<int>& dist,
    vector<int>& q, vector<char>& danhDau,
    int soMucTieu) {

    int n = kho.R * kho.C;

    fill(dist.begin(), dist.end(), -1);

    int dau = 0, cuoi = 0;

    dist[start] = 0;
    q[cuoi++] = start;

    if (danhDau[start] && --soMucTieu == 0) return;

    while (dau < cuoi) {
        int u = q[dau++];

        int r = u / kho.C;
        int c = u % kho.C;

        int v[4] = {
            r > 0 ? u - kho.C : -1,
            r + 1 < kho.R ? u + kho.C : -1,
            c > 0 ? u - 1 : -1,
            c + 1 < kho.C ? u + 1 : -1
        };

        for (int i = 0; i < 4; i++) {
            int x = v[i];

            if (x == -1) continue;
            if (!kho.diDuoc[x] || dist[x] != -1) continue;

            dist[x] = dist[u] + 1;
            q[cuoi++] = x;

            if (danhDau[x]) {
                soMucTieu--;
                if (soMucTieu == 0) return;
            }
        }
    }
}

KetQua giai(Kho& kho, vector<int> diem) {
    KetQua kq;
    int k = diem.size();
    int m = k - 1;
    int n = kho.R * kho.C;

    vector<int> dist(n), q(n);
    vector<char> danhDau(n, 0);

    int soMucTieu = 0;

    for (int x : diem) {
        if (!danhDau[x]) {
            danhDau[x] = 1;
            soMucTieu++;
        }
    }

    vector<vector<long long>> d(k, vector<long long>(k, INF));

    for (int i = 0; i < k; i++) {
        bfs(kho, diem[i], dist, q, danhDau, soMucTieu);

        for (int j = 0; j < k; j++) {
            if (dist[diem[j]] != -1) {
                d[i][j] = dist[diem[j]];
            }
        }
    }

    for (int x : diem) danhDau[x] = 0;

    for (int i = 1; i < k; i++) {
        if (d[0][i] == INF) {
            kq.trangThai = 1;
            kq.soBuoc = -1;
            kq.duongDi = "-";
            return kq;
        }
    }

    int full = (1 << m) - 1;

    vector<vector<long long>> dp(1 << m, vector<long long>(m, INF));
    vector<vector<int>> cha(1 << m, vector<int>(m, -1));

    for (int i = 0; i < m; i++) {
        dp[1 << i][i] = d[0][i + 1];
    }

    for (int mask = 1; mask <= full; mask++) {
        for (int i = 0; i < m; i++) {
            if (!(mask & (1 << i))) continue;
            if (dp[mask][i] == INF) continue;

            for (int j = 0; j < m; j++) {
                if (mask & (1 << j)) continue;

                int newMask = mask | (1 << j);
                long long cost = dp[mask][i] + d[i + 1][j + 1];

                if (cost < dp[newMask][j]) {
                    dp[newMask][j] = cost;
                    cha[newMask][j] = i;
                }
            }
        }
    }

    int last = 0;

    for (int i = 1; i < m; i++) {
        if (dp[full][i] < dp[full][last]) {
            last = i;
        }
    }

    kq.trangThai = 0;
    kq.soBuoc = dp[full][last];

    vector<int> thuTu;

    int mask = full;

    while (last != -1) {
        thuTu.push_back(last + 1);

        int p = cha[mask][last];
        mask ^= (1 << last);
        last = p;
    }

    thuTu.push_back(0);
    reverse(thuTu.begin(), thuTu.end());

    vector<int> duong;
    duong.push_back(diem[0]);

    int daDi = 0;

    for (int i = 0; i + 1 < (int)thuTu.size() && daDi < 10; i++) {
        int a = diem[thuTu[i]];
        int b = diem[thuTu[i + 1]];

        if (a == b) continue;

        danhDau[a] = 1;
        bfs(kho, b, dist, q, danhDau, 1);
        danhDau[a] = 0;

        int cur = a;

        while (cur != b && daDi < 10) {
            int r = cur / kho.C;
            int c = cur % kho.C;

            int v[4] = {
                r > 0 ? cur - kho.C : -1,
                r + 1 < kho.R ? cur + kho.C : -1,
                c > 0 ? cur - 1 : -1,
                c + 1 < kho.C ? cur + 1 : -1
            };

            for (int j = 0; j < 4; j++) {
                int x = v[j];

                if (x != -1 && kho.diDuoc[x] &&
                    dist[x] == dist[cur] - 1) {
                    cur = x;
                    break;
                }
            }

            duong.push_back(cur);
            daDi++;
        }
    }

    string s = "";

    for (int i = 0; i < (int)duong.size(); i++) {
        if (i > 0) s += " ";

        int r = duong[i] / kho.C;
        int c = duong[i] % kho.C;

        s += "(" + to_string(r) + "," + to_string(c) + ")";
    }

    if (kq.soBuoc > 10) s += " ...";

    kq.duongDi = s;

    return kq;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    Kho kho;

    if (!docKho(kho)) return 0;

    string s;
    if (!docDong(cin, s)) return 0;

    int Q = atoi(s.c_str());

    vector<KetQua> ketQua;

    for (int i = 0; i < Q; i++) {
        getline(cin, s);

        vector<int> diem;

        if (!docDiem(kho, s, diem)) {
            ketQua.push_back({ 2, -1, "-" });
        }
        else {
            ketQua.push_back(giai(kho, diem));
        }
    }

    for (KetQua x : ketQua) {
        if (x.trangThai == 2) cout << "INVALID\n";
        else if (x.trangThai == 1) cout << "-1\n";
        else cout << x.soBuoc << "\n";
    }

    for (KetQua x : ketQua) {
        cout << x.duongDi << "\n";
    }

    return 0;
}
