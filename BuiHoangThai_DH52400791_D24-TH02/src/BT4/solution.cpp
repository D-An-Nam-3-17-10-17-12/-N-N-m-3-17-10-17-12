#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <sstream>

using namespace std;

const int MAX_KEYS = 20;

struct BTreeNode {
    bool isLeaf;
    vector<string> keys;
    vector<BTreeNode*> children;

    explicit BTreeNode(bool leaf) : isLeaf(leaf) {}
};

class BTree {
private:
    BTreeNode* root;

    struct SplitResult {
        bool split;
        string middleKey;
        BTreeNode* rightNode;

        SplitResult() : split(false), rightNode(nullptr) {}
        SplitResult(const string& key, BTreeNode* right)
            : split(true), middleKey(key), rightNode(right) {}
    };

    SplitResult insertRecursive(BTreeNode* node, const string& value) {
        if (node->isLeaf) {
            vector<string>::iterator it =
                lower_bound(node->keys.begin(), node->keys.end(), value);
            node->keys.insert(it, value);
        } else {
            size_t pos = 0;
            while (pos < node->keys.size() && value > node->keys[pos]) {
                ++pos;
            }

            SplitResult childResult = insertRecursive(node->children[pos], value);
            if (childResult.split) {
                node->keys.insert(node->keys.begin() + static_cast<long long>(pos),
                                  childResult.middleKey);
                node->children.insert(
                    node->children.begin() + static_cast<long long>(pos + 1),
                    childResult.rightNode
                );
            }
        }

        if (node->keys.size() <= MAX_KEYS) {
            return SplitResult();
        }

        // Khi co 21 khoa: 10 khoa ben trai, 1 khoa day len,
        // 10 khoa ben phai.
        const size_t middleIndex = node->keys.size() / 2;
        string middleKey = node->keys[middleIndex];

        BTreeNode* rightNode = new BTreeNode(node->isLeaf);

        rightNode->keys.assign(node->keys.begin() + static_cast<long long>(middleIndex + 1),
                               node->keys.end());
        node->keys.resize(middleIndex);

        if (!node->isLeaf) {
            rightNode->children.assign(
                node->children.begin() + static_cast<long long>(middleIndex + 1),
                node->children.end()
            );
            node->children.resize(middleIndex + 1);
        }

        return SplitResult(middleKey, rightNode);
    }

    void destroy(BTreeNode* node) {
        if (node == nullptr) return;
        for (BTreeNode* child : node->children) {
            destroy(child);
        }
        delete node;
    }

public:
    BTree() : root(new BTreeNode(true)) {}

    ~BTree() {
        destroy(root);
    }

    void insert(const string& value) {
        SplitResult result = insertRecursive(root, value);
        if (result.split) {
            BTreeNode* newRoot = new BTreeNode(false);
            newRoot->keys.push_back(result.middleKey);
            newRoot->children.push_back(root);
            newRoot->children.push_back(result.rightNode);
            root = newRoot;
        }
    }

    int searchSteps(const string& value) const {
        BTreeNode* current = root;
        int steps = 0;

        while (current != nullptr) {
            ++steps;

            size_t pos = 0;
            while (pos < current->keys.size() && value > current->keys[pos]) {
                ++pos;
            }

            if (pos < current->keys.size() && current->keys[pos] == value) {
                return steps;
            }

            if (current->isLeaf) {
                return -steps;
            }

            current = current->children[pos];
        }

        return -steps;
    }
};

bool isDigits(const string& value) {
    if (value.empty()) return false;
    for (char c : value) {
        if (c < '0' || c > '9') return false;
    }
    return true;
}

bool isPhoneNumber(const string& value) {
    return value.size() == 13 && isDigits(value);
}

bool parseSmallNumber(const string& token, int& value) {
    if (!isDigits(token)) return false;

    try {
        size_t pos = 0;
        long long parsed = stoll(token, &pos);
        if (pos != token.size() || parsed >= 2147483647LL) return false;
        value = static_cast<int>(parsed);
    } catch (...) {
        return false;
    }

    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string line;
    if (!getline(cin, line)) return 0;

    string a, b, extra;
    {
        stringstream ss(line);
        if (!(ss >> a >> b) || (ss >> extra)) return 0;
    }

    if (!isPhoneNumber(a) || !isPhoneNumber(b) || a >= b) return 0;

    if (!getline(cin, line)) return 0;
    int n;
    {
        stringstream ss(line);
        string token;
        if (!(ss >> token) || (ss >> extra) || !parseSmallNumber(token, n)) return 0;
    }
    if (n < 1 || n > 10000) return 0;

    BTree tree;

    for (int i = 0; i < n; ++i) {
        if (!getline(cin, line)) return 0;
        string phone;
        string trailing;
        stringstream ss(line);
        if (!(ss >> phone) || (ss >> trailing)) return 0;
        if (!isPhoneNumber(phone) || phone < a || phone > b) return 0;
        tree.insert(phone);
    }

    if (!getline(cin, line)) return 0;
    int q;
    {
        stringstream ss(line);
        string token;
        if (!(ss >> token) || (ss >> extra) || !parseSmallNumber(token, q)) return 0;
    }
    if (q < 1 || q > 1000) return 0;

    for (int i = 0; i < q; ++i) {
        if (!getline(cin, line)) {
            cout << "INVALID\n";
            continue;
        }

        string query;
        string trailing;
        stringstream ss(line);

        if (!(ss >> query) || (ss >> trailing) || !isPhoneNumber(query)) {
            cout << "INVALID\n";
        } else {
            cout << tree.searchSteps(query) << '\n';
        }
    }

    return 0;
}
