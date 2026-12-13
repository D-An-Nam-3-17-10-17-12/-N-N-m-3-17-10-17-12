#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <unordered_set>
using namespace std;
using namespace std;
struct Order {
    long long priority;
    long long seq;
    string id;
};
struct Cmp {
    bool operator()(const Order& a, const Order& b) const {
        if (a.priority != b.priority) return a.priority < b.priority;
        return a.seq > b.seq;
    }
};
static vector<string> splitTokens(const string& line) {
    vector<string> tokens;
    string cur;
    for (char c : line) {
        if (c == ' ' || c == '\t' || c == '\r') {
            if (!cur.empty()) { tokens.push_back(cur); cur.clear(); }
        }
        else {
            cur += c;
        }
    }
    if (!cur.empty()) tokens.push_back(cur);
    return tokens;
}
static bool parsePriority(const string& s, long long& value) {
    if (s.empty()) return false;
    long long v = 0;
    for (char c : s) {
        if (c < '0' || c > '9') return false;
        v = v * 10 + (c - '0');
        if (v > 1000000000LL) return false;
    }
    if (v < 1) return false;
    value = v;
    return true;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    priority_queue<Order, vector<Order>, Cmp> pq;
    unordered_set<string> seenIds;\
    long long seqCounter = 0;

    string line;
    if (!getline(cin, line)) return 0;
    long long Q = 0;
    {
        vector<string> t = splitTokens(line);
        if (!t.empty()) {
            for (char c : t[0]) {
                if (c < '0' || c > '9') break;
                Q = Q * 10 + (c - '0');
            }
        }
    }
    for (long long i = 0; i < Q; i++) {
        if (!getline(cin, line)) break;
        vector<string> t = splitTokens(line);

        if (t.empty()) {
            cout << "INVALID\n";
            continue;
        }
        const string& cmd = t[0];
        if (cmd == "ORDER") {
            long long p;
            if (t.size() != 3 || t[1].size() > 20 || !parsePriority(t[2], p)) {
                cout << "INVALID\n";
            }
            else if (seenIds.count(t[1])) {
                cout << "DUPLICATE\n";
            }
            else {
                seenIds.insert(t[1]);
                pq.push({ p, seqCounter++, t[1] });
                cout << "OK\n";
            }
        }
        else if (cmd == "NEXT") {
            if (t.size() != 1) {
                cout << "INVALID\n";
            }
            else if (pq.empty()) {
                cout << "EMPTY\n";
            }
            else {
                Order top = pq.top();
                pq.pop();
                cout << top.id << " " << top.priority << "\n";
            }
        }
        else if (cmd == "PEEK") {
            if (t.size() != 1) {
                cout << "INVALID\n";
            }
            else if (pq.empty()) {
                cout << "EMPTY\n";
            }
            else {
                cout << pq.top().id << " " << pq.top().priority << "\n";
            }
        }
        else if (cmd == "SIZE") {
            if (t.size() != 1) cout << "INVALID\n";
            else cout << pq.size() << "\n";
        }
        else {
            cout << "INVALID\n";
        }
    }
    return 0;
}
