#include <iostream>
#include <vector>
#include <string>
#include <sstream>

using namespace std;

// Bậc tối thiểu t = 11 => Số khóa tối đa trong 1 nút trước khi tách là 2t - 1 = 21.
// Sau khi tách, các nút chứa tối đa 20 khóa (đảm bảo đọc <= 20 số mỗi bước).
const int T_DEGREE = 11;

struct BTreeNode {
    vector<string> keys;
    vector<BTreeNode*> children;
    bool isLeaf;

    BTreeNode(bool leaf) : isLeaf(leaf) {}
};

class BTree {
private:
    BTreeNode* root;

    // Tách nút con y (đã đầy 2*T_DEGREE - 1 khóa) tại vị trí i của nút cha x
    void splitChild(BTreeNode* x, int i, BTreeNode* y) {
        BTreeNode* z = new BTreeNode(y->isLeaf);

        // Chuyển T_DEGREE - 1 khóa cuối của y sang z
        for (int j = 0; j < T_DEGREE - 1; j++) {
            z->keys.push_back(y->keys[j + T_DEGREE]);
        }

        // Nếu y không phải lá, chuyển T_DEGREE con cuối của y sang z
        if (!y->isLeaf) {
            for (int j = 0; j < T_DEGREE; j++) {
                z->children.push_back(y->children[j + T_DEGREE]);
            }
            y->children.resize(T_DEGREE);
        }

        string medianKey = y->keys[T_DEGREE - 1];
        y->keys.resize(T_DEGREE - 1);

        // Chèn con mới z và khóa trung vị vào nút cha x
        x->children.insert(x->children.begin() + i + 1, z);
        x->keys.insert(x->keys.begin() + i, medianKey);
    }

    // Chèn khóa k vào nút x chưa đầy
    void insertNonFull(BTreeNode* x, const string& k) {
        int i = (int)x->keys.size() - 1;

        if (x->isLeaf) {
            x->keys.push_back("");
            while (i >= 0 && k < x->keys[i]) {
                x->keys[i + 1] = x->keys[i];
                i--;
            }
            x->keys[i + 1] = k;
        }
        else {
            while (i >= 0 && k < x->keys[i]) {
                i--;
            }
            i++;
            if ((int)x->children[i]->keys.size() == 2 * T_DEGREE - 1) {
                splitChild(x, i, x->children[i]);
                if (k > x->keys[i]) {
                    i++;
                }
            }
            insertNonFull(x->children[i], k);
        }
    }

public:
    BTree() {
        root = nullptr;
    }

    void insert(const string& k) {
        if (root == nullptr) {
            root = new BTreeNode(true);
            root->keys.push_back(k);
        }
        else {
            if ((int)root->keys.size() == 2 * T_DEGREE - 1) {
                BTreeNode* s = new BTreeNode(false);
                s->children.push_back(root);
                splitChild(s, 0, root);
                int i = 0;
                if (s->keys[0] < k) {
                    i++;
                }
                insertNonFull(s->children[i], k);
                root = s;
            }
            else {
                insertNonFull(root, k);
            }
        }
    }

    // Trả về số bước đọc nút: dương nếu thấy, âm nếu không thấy
    int searchSteps(const string& k) {
        BTreeNode* curr = root;
        int steps = 0;

        while (curr != nullptr) {
            steps++; // Đọc 1 nút (tối đa 20 số) tính là 1 bước
            int i = 0;
            while (i < (int)curr->keys.size() && k > curr->keys[i]) {
                i++;
            }
            if (i < (int)curr->keys.size() && k == curr->keys[i]) {
                return steps;
            }
            if (curr->isLeaf) {
                return -steps;
            }
            curr = curr->children[i];
        }
        return -steps;
    }
};

// Kiểm tra chuỗi số điện thoại hợp lệ: đúng 12 chữ số '0'-'9'
bool isValidPhone(const string& s) {
    if (s.length() != 12) return false;
    for (char c : s) {
        if (c < '0' || c > '9') return false;
    }
    return true;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    string A, B;
    if (!(cin >> A >> B)) return 0;

    int N;
    if (!(cin >> N)) return 0;

    BTree tree;
    for (int i = 0; i < N; i++) {
        string phone;
        cin >> phone;
        tree.insert(phone);
    }

    int Q;
    if (!(cin >> Q)) return 0;

    string dummy;
    getline(cin, dummy); // Xóa ký tự xuống dòng thừa

    for (int i = 0; i < Q; i++) {
        string line;
        if (!getline(cin, line)) break;

        stringstream ss(line);
        string queryPhone, extra;
        if (!(ss >> queryPhone) || (ss >> extra) || !isValidPhone(queryPhone)) {
            cout << "INVALID\n";
            continue;
        }

        cout << tree.searchSteps(queryPhone) << "\n";
    }

    return 0;
}