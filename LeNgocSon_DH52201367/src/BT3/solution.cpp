#include <iostream>
#include <string>
#include <queue>
#include <unordered_set>
#include <sstream>
#include <vector>

using namespace std;

struct Order {
    string id;
    long long priority;
    long long seq; // Số thứ tự đến của đơn hàng
};

// Bộ so sánh cho Max-Heap (priority_queue mặc định lấy phần tử "lớn nhất")
struct OrderCompare {
    bool operator()(const Order& a, const Order& b) const {
        if (a.priority != b.priority) {
            return a.priority < b.priority; // Priority lớn hơn đứng trên
        }
        return a.seq > b.seq; // Cùng priority: seq nhỏ hơn (đến trước) đứng trên
    }
};

// Hàm kiểm tra chuỗi số hợp lệ (chỉ gồm chữ số '0'-'9', giá trị thuộc [1, 10^9])
bool parseValidNumber(const string& s, long long& outVal) {
    if (s.empty() || s.length() > 10) return false;
    for (char c : s) {
        if (c < '0' || c > '9') return false;
    }
    try {
        outVal = stoll(s);
    }
    catch (...) {
        return false;
    }
    return (outVal >= 1 && outVal <= 1000000000LL);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    string line;
    if (!getline(cin, line)) return 0;

    long long Q = 0;
    stringstream sq(line);
    if (!(sq >> Q)) return 0;

    priority_queue<Order, vector<Order>, OrderCompare> pq;
    unordered_set<string> seenOrders;
    long long currentSeq = 0;

    for (long long i = 0; i < Q; ) {
        if (!getline(cin, line)) break;
        if (line.empty()) continue;
        i++;

        stringstream ss(line);
        string cmd;
        if (!(ss >> cmd)) {
            cout << "INVALID\n";
            continue;
        }

        if (cmd == "ORDER") {
            string id, prioStr, extra;
            if (!(ss >> id >> prioStr) || (ss >> extra) || id.length() > 20) {
                cout << "INVALID\n";
                continue;
            }

            long long priority;
            if (!parseValidNumber(prioStr, priority)) {
                cout << "INVALID\n";
                continue;
            }

            if (seenOrders.count(id)) {
                cout << "DUPLICATE\n";
            }
            else {
                seenOrders.insert(id);
                currentSeq++;
                pq.push({ id, priority, currentSeq });
                cout << "OK\n";
            }
        }
        else if (cmd == "NEXT") {
            string extra;
            if (ss >> extra) {
                cout << "INVALID\n";
                continue;
            }
            if (pq.empty()) {
                cout << "EMPTY\n";
            }
            else {
                Order topOrder = pq.top();
                pq.pop();
                cout << topOrder.id << " " << topOrder.priority << "\n";
            }
        }
        else if (cmd == "PEEK") {
            string extra;
            if (ss >> extra) {
                cout << "INVALID\n";
                continue;
            }
            if (pq.empty()) {
                cout << "EMPTY\n";
            }
            else {
                Order topOrder = pq.top();
                cout << topOrder.id << " " << topOrder.priority << "\n";
            }
        }
        else if (cmd == "SIZE") {
            string extra;
            if (ss >> extra) {
                cout << "INVALID\n";
                continue;
            }
            cout << pq.size() << "\n";
        }
        else {
            cout << "INVALID\n";
        }
    }

    return 0;
}