#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;
const int MAXK = 20;          
struct Node 
{
    vector<string> keys;       
    vector<Node*> children;    
};
vector<string> danhba;              
Node* build(int l, int r) 
{
    Node* node = new Node();
    int n = r - l;
    if (n <= MAXK)
    {
        for (int i = l; i < r; i++)
            node->keys.push_back(danhba[i]);
        return node;
    }
    int k = min(MAXK + 1, (n + 1) / 2);   
    int conlai = n - (k - 1);            
    int coban = conlai / k;
    int du = conlai % k;
    int pos = l;
    for (int i = 0; i < k; i++) 
    {
        int size = coban + (i < du ? 1 : 0);
        node->children.push_back(build(pos, pos + size));
        pos += size;
        if (i < k - 1) 
        {               
            node->keys.push_back(danhba[pos]);
            pos++;
        }
    }
    return node;
}
bool hopLe(const string& s) 
{
    if (s.size() != 12) 
        return false;
    for (char c : s)
        if (c < '0' || c > '9') 
            return false;
    return true;
}
int timKiem(Node* root, const string& x)
{
    int buoc = 0;
    Node* cur = root;
    while (cur != NULL) 
    {
        buoc++;                           
        int i = 0;
        while (i < (int)cur->keys.size() && x > cur->keys[i])
            i++;
        if (i < (int)cur->keys.size() && x == cur->keys[i])
            return buoc;                  
        if (cur->children.empty())        
            return -buoc;
        cur = cur->children[i];         
    }
    return -buoc;
}
void docDanhBa() 
{
    string A, B;
    int N;
    cin >> A >> B;
    cin >> N;
    danhba.resize(N);
    for (int i = 0; i < N; i++) 
        cin >> danhba[i];
    sort(danhba.begin(), danhba.end());
}
void xuLyTruyVan(Node* root)
{
    int Q;
    cin >> Q;
    while (Q--) 
    {
        string x;
        cin >> x;
        if (!hopLe(x)) 
            cout << "INVALID" << endl;
        else 
            cout << timKiem(root, x) << endl;
    }
}
int main() 
{
    docDanhBa();                       
    Node* root = build(0, (int)danhba.size());   
    xuLyTruyVan(root);                 
    return 0;
}