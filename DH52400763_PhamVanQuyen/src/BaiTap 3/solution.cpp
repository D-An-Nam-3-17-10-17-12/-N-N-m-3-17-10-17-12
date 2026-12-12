#include <iostream>
#include <string>
#include <sstream>
#include <queue>
#include <unordered_set>
using namespace std;

struct Order {
    string id;
    long long priority;
    long long orderCount;
};

// So sanh de tao Max Heap:
// Uu tien priority lon hon.
// Neu priority bang nhau, uu tien don den truoc.
struct Compare {
    bool operator()(const Order& a, const Order& b) const {
        if (a.priority != b.priority) {
            return a.priority < b.priority;
        }
        return a.orderCount > b.orderCount;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int Q;
    string firstLine;

    if (!getline(cin, firstLine)) {
        return 0;
    }

    stringstream ss(firstLine);
    string extra;

    if (!(ss >> Q) || (ss >> extra) || Q < 1 || Q > 100000) {
        return 0;
    }

    priority_queue<Order, vector<Order>, Compare> pq;

    // Luu tat ca ma don hang da tung duoc them.
    unordered_set<string> usedIds;

    long long orderCount = 0;

    for (int i = 0; i < Q; i++) {
        string line;

        if (!getline(cin, line)) {
            cout << "INVALID\n";
            continue;
        }

        stringstream cmdStream(line);
        string command;
        string id;
        string priorityStr;

        if (!(cmdStream >> command)) {
            cout << "INVALID\n";
            continue;
        }

        if (command == "ORDER") {
            string extraArg;

            if (!(cmdStream >> id >> priorityStr) ||
                (cmdStream >> extraArg)) {
                cout << "INVALID\n";
                continue;
            }

            // Kiem tra do dai ma don.
            if (id.length() > 20 || id.empty()) {
                cout << "INVALID\n";
                continue;
            }

            // Kiem tra priority chi gom cac chu so.
            bool valid = true;

            for (char c : priorityStr) {
                if (c < '0' || c > '9') {
                    valid = false;
                    break;
                }
            }

            if (!valid || priorityStr.empty()) {
                cout << "INVALID\n";
                continue;
            }

            // Chuyen priority sang so.
            long long priority = 0;

            try {
                size_t pos;
                priority = stoll(priorityStr, &pos);

                if (pos != priorityStr.length() ||
                    priority < 1 || priority > 1000000000LL) {
                    cout << "INVALID\n";
                    continue;
                }
            }
            catch (...) {
                cout << "INVALID\n";
                continue;
            }

            // Kiem tra ma don da tung ton tai.
            if (usedIds.find(id) != usedIds.end()) {
                cout << "DUPLICATE\n";
                continue;
            }

            usedIds.insert(id);

            Order newOrder;
            newOrder.id = id;
            newOrder.priority = priority;
            newOrder.orderCount = orderCount++;

            pq.push(newOrder);

            cout << "OK\n";
        }

        else if (command == "NEXT") {
            string extraArg;

            if (cmdStream >> extraArg) {
                cout << "INVALID\n";
                continue;
            }

            if (pq.empty()) {
                cout << "EMPTY\n";
            }
            else {
                Order current = pq.top();
                pq.pop();

                cout << current.id << " "
                    << current.priority << "\n";
            }
        }

        else if (command == "PEEK") {
            string extraArg;

            if (cmdStream >> extraArg) {
                cout << "INVALID\n";
                continue;
            }

            if (pq.empty()) {
                cout << "EMPTY\n";
            }
            else {
                Order current = pq.top();

                cout << current.id << " "
                    << current.priority << "\n";
            }
        }

        else if (command == "SIZE") {
            string extraArg;

            if (cmdStream >> extraArg) {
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