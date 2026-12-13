#include <iostream>
#include <string>
#include <sstream>
#include <queue>
#include <unordered_set>
#include <vector>
using namespace std;

struct Order {
    string id;
    long long priority;
    long long arrival;
};

struct CompareOrder {
    bool operator()(const Order& a, const Order& b) const {
        if (a.priority != b.priority) return a.priority < b.priority;
        return a.arrival > b.arrival;
    }
};

bool parsePriority(const string& s, long long& value) {
    if (s.empty()) return false;
    for (char c : s) if (c < '0' || c > '9') return false;
    try {
        size_t pos = 0;
        value = stoll(s, &pos);
        if (pos != s.size()) return false;
    } catch (...) {
        return false;
    }
    return value >= 1 && value <= 1000000000LL;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string line;
    if (!getline(cin, line)) return 0;

    stringstream firstLine(line);
    string qToken, extra;
    long long qValue;
    if (!(firstLine >> qToken) || (firstLine >> extra)) return 0;
    if (!parsePriority(qToken, qValue) || qValue > 100000) return 0;

    int q = static_cast<int>(qValue);
    priority_queue<Order, vector<Order>, CompareOrder> waiting;
    unordered_set<string> usedIds;
    long long arrivalCounter = 0;

    for (int i = 0; i < q; ++i) {
        if (!getline(cin, line)) {
            cout << "INVALID\n";
            continue;
        }

        stringstream ss(line);
        vector<string> tokens;
        string token;
        while (ss >> token) tokens.push_back(token);

        if (tokens.empty()) {
            cout << "INVALID\n";
            continue;
        }

        const string& command = tokens[0];

        if (command == "ORDER") {
            if (tokens.size() != 3) {
                cout << "INVALID\n";
                continue;
            }
            const string& id = tokens[1];
            long long priorityValue;
            if (id.size() > 20 || !parsePriority(tokens[2], priorityValue)) {
                cout << "INVALID\n";
                continue;
            }
            if (usedIds.count(id)) {
                cout << "DUPLICATE\n";
                continue;
            }
            usedIds.insert(id);
            waiting.push({id, priorityValue, arrivalCounter++});
            cout << "OK\n";
        } else if (command == "NEXT") {
            if (tokens.size() != 1) {
                cout << "INVALID\n";
            } else if (waiting.empty()) {
                cout << "EMPTY\n";
            } else {
                Order current = waiting.top();
                waiting.pop();
                cout << current.id << ' ' << current.priority << '\n';
            }
        } else if (command == "PEEK") {
            if (tokens.size() != 1) {
                cout << "INVALID\n";
            } else if (waiting.empty()) {
                cout << "EMPTY\n";
            } else {
                const Order& current = waiting.top();
                cout << current.id << ' ' << current.priority << '\n';
            }
        } else if (command == "SIZE") {
            if (tokens.size() != 1) cout << "INVALID\n";
            else cout << waiting.size() << '\n';
        } else {
            cout << "INVALID\n";
        }
    }
    return 0;
}
