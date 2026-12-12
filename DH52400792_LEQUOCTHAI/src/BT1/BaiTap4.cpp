//Bài 4 – Tra cứu danh bạ bằng B-Tree

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// Moi nut B-Tree chua toi da 20 so
const int MAX_KEYS = 20;

// Cau truc nut B-Tree
struct Node
{
    vector<long long> keys;
    vector<Node*> children;

    bool leaf;

    Node(bool isLeaf)
    {
        leaf = isLeaf;
    }
};

// Lop quan ly B-Tree
class BTree
{
private:
    Node* root;

    // Chia nut khi co 21 khoa
    void splitNode(Node* node, long long& midKey, Node*& right)
    {
        int mid = node->keys.size() / 2;

        midKey = node->keys[mid];

        right = new Node(node->leaf);

        // Chuyen cac khoa ben phai sang nut moi
        for (int i = mid + 1; i < (int)node->keys.size(); i++)
        {
            right->keys.push_back(node->keys[i]);
        }

        // Neu khong phai nut la, chuyen ca cac nut con
        if (!node->leaf)
        {
            for (int i = mid + 1; i < (int)node->children.size(); i++)
            {
                right->children.push_back(node->children[i]);
            }

            node->children.resize(mid + 1);
        }

        // Giu lai cac khoa ben trai
        node->keys.resize(mid);
    }

    // Chen khoa vao B-Tree
    bool insertNode(Node* node, long long key,
        long long& midKey, Node*& right)
    {
        int pos = lower_bound(
            node->keys.begin(),
            node->keys.end(),
            key
        ) - node->keys.begin();

        // Neu la nut la
        if (node->leaf)
        {
            node->keys.insert(node->keys.begin() + pos, key);
        }
        else
        {
            // Chen vao nut con phu hop
            long long childMid;
            Node* childRight = nullptr;

            bool split = insertNode(
                node->children[pos],
                key,
                childMid,
                childRight
            );

            // Neu nut con bi tach
            if (split)
            {
                node->keys.insert(
                    node->keys.begin() + pos,
                    childMid
                );

                node->children.insert(
                    node->children.begin() + pos + 1,
                    childRight
                );
            }
        }

        // Neu vuot qua 20 khoa thi tach nut
        if ((int)node->keys.size() > MAX_KEYS)
        {
            splitNode(node, midKey, right);
            return true;
        }

        return false;
    }

    // Giai phong bo nho
    void deleteTree(Node* node)
    {
        if (node == nullptr)
            return;

        for (Node* child : node->children)
        {
            deleteTree(child);
        }

        delete node;
    }

public:

    BTree()
    {
        root = new Node(true);
    }

    ~BTree()
    {
        deleteTree(root);
    }

    // Them mot so dien thoai
    void insert(long long key)
    {
        long long midKey;
        Node* right = nullptr;

        bool split = insertNode(
            root,
            key,
            midKey,
            right
        );

        // Neu nut goc bi tach
        if (split)
        {
            Node* newRoot = new Node(false);

            newRoot->keys.push_back(midKey);
            newRoot->children.push_back(root);
            newRoot->children.push_back(right);

            root = newRoot;
        }
    }

    // Tim kiem va dem so buoc
    int search(long long key)
    {
        Node* current = root;
        int steps = 0;

        while (current != nullptr)
        {
            // Moi nut duoc doc tinh la 1 buoc
            steps++;

            int pos = lower_bound(
                current->keys.begin(),
                current->keys.end(),
                key
            ) - current->keys.begin();

            // Tim thay so dien thoai
            if (pos < (int)current->keys.size() &&
                current->keys[pos] == key)
            {
                return steps;
            }

            // Neu la nut la ma khong tim thay
            if (current->leaf)
            {
                return -steps;
            }

            // Di xuong nut con phu hop
            current = current->children[pos];
        }

        return -steps;
    }
};

// Kiem tra chuoi co dung 12 chu so hay khong
bool kiemTraSoDienThoai(string s)
{
    if (s.length() != 12)
        return false;

    for (char c : s)
    {
        if (c < '0' || c > '9')
            return false;
    }

    return true;
}

// Chuyen chuoi thanh so long long
long long chuyenSo(string s)
{
    long long result = 0;

    for (char c : s)
    {
        result = result * 10 + (c - '0');
    }

    return result;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string A, B;

    // Nhap khoang gia tri
    cin >> A >> B;

    if (!kiemTraSoDienThoai(A) ||
        !kiemTraSoDienThoai(B))
    {
        return 0;
    }

    long long minValue = chuyenSo(A);
    long long maxValue = chuyenSo(B);

    if (minValue >= maxValue)
        return 0;

    // Nhap so luong dien thoai
    int N;
    cin >> N;

    if (N < 1 || N > 10000)
        return 0;

    // Khoi tao B-Tree
    BTree tree;

    // Nhap va chen cac so dien thoai
    for (int i = 0; i < N; i++)
    {
        string phone;
        cin >> phone;

        if (kiemTraSoDienThoai(phone))
        {
            long long number = chuyenSo(phone);

            if (number >= minValue && number <= maxValue)
            {
                tree.insert(number);
            }
        }
    }

    // Nhap so luong truy van
    int Q;
    cin >> Q;

    if (Q < 1 || Q > 1000)
        return 0;

    // Xu ly cac yeu cau tim kiem
    for (int i = 0; i < Q; i++)
    {
        string phone;
        cin >> phone;

        // Kiem tra dinh dang
        if (!kiemTraSoDienThoai(phone))
        {
            cout << "INVALID\n";
            continue;
        }

        long long number = chuyenSo(phone);

        // Tim kiem trong B-Tree
        int result = tree.search(number);

        cout << result << "\n";
    }

    return 0;
}
