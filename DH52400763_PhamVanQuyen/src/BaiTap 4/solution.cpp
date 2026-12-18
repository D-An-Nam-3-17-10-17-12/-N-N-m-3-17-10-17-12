#include <iostream>
#include <string>
using namespace std;

const int MAX = 20;

// Cau truc nut B-Tree
struct Node {
    string key[MAX + 1];
    Node* child[MAX + 2];
    int n;
    bool leaf;

    Node(bool isLeaf) {
        n = 0;
        leaf = isLeaf;
        for (int i = 0; i < MAX + 2; i++)
            child[i] = NULL;
    }
};

// Thong tin khi tach nut
struct Split {
    bool divided;
    string mid;
    Node* right;
};

// Chen mot so vao B-Tree
Split insertNode(Node* p, string x) {
    int i = p->n - 1;

    if (p->leaf) {
        // Tim vi tri chen
        while (i >= 0 && p->key[i] > x) {
            p->key[i + 1] = p->key[i];
            i--;
        }
        p->key[i + 1] = x;
        p->n++;
    }
    else {
        // Tim nut con phu hop
        while (i >= 0 && p->key[i] > x)
            i--;

        i++;

        Split s = insertNode(p->child[i], x);

        if (s.divided) {
            // Day cac khoa sang phai
            for (int j = p->n; j > i; j--)
                p->key[j] = p->key[j - 1];

            for (int j = p->n + 1; j > i + 1; j--)
                p->child[j] = p->child[j - 1];

            p->key[i] = s.mid;
            p->child[i + 1] = s.right;
            p->n++;
        }
    }

    // Neu nut co 21 khoa thi tach nut
    if (p->n > MAX) {
        int m = p->n / 2;

        Node* right = new Node(p->leaf);
        right->n = p->n - m - 1;

        // Chuyen khoa sang nut phai
        for (int j = 0; j < right->n; j++)
            right->key[j] = p->key[m + 1 + j];

        // Chuyen cac nut con
        if (!p->leaf) {
            for (int j = 0; j <= right->n; j++)
                right->child[j] = p->child[m + 1 + j];
        }

        string mid = p->key[m];
        p->n = m;

        return { true, mid, right };
    }

    return { false, "", NULL };
}

// Chen vao cay
void insert(Node*& root, string x) {
    if (root == NULL) {
        root = new Node(true);
        root->key[0] = x;
        root->n = 1;
        return;
    }

    Split s = insertNode(root, x);

    if (s.divided) {
        Node* newRoot = new Node(false);
        newRoot->key[0] = s.mid;
        newRoot->child[0] = root;
        newRoot->child[1] = s.right;
        newRoot->n = 1;
        root = newRoot;
    }
}

// Kiem tra so dien thoai hop le
bool valid(string s) {
    if (s.length() != 12)
        return false;

    for (int i = 0; i < s.length(); i++) {
        if (s[i] < '0' || s[i] > '9')
            return false;
    }

    return true;
}

// Tim kiem tren B-Tree
int search(Node* root, string x) {
    int steps = 0;
    Node* p = root;

    while (p != NULL) {
        // Moi nut duoc doc tinh 1 buoc
        steps++;

        int i = 0;

        while (i < p->n && x > p->key[i])
            i++;

        // Tim thay
        if (i < p->n && x == p->key[i])
            return steps;

        // Neu khong tim thay thi di xuong nut con
        if (p->leaf)
            return -steps;

        p = p->child[i];
    }

    return -steps;
}

int main() {
    string A, B;
    cin >> A >> B;

    int N;
    cin >> N;

    Node* root = NULL;

    // Nhap danh ba va xay dung B-Tree
    for (int i = 0; i < N; i++) {
        string x;
        cin >> x;
        insert(root, x);
    }

    int Q;
    cin >> Q;

    // Tim kiem cac so dien thoai
    for (int i = 0; i < Q; i++) {
        string x;
        cin >> x;

        if (!valid(x)) {
            cout << "INVALID" << endl;
        }
        else {
            cout << search(root, x) << endl;
        }
    }

    return 0;
}