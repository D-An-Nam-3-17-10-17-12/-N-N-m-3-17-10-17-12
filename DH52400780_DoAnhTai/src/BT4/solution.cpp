#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <algorithm>
using namespace std;

const int MAX_KEYS = 20;
struct Node
{
	vector<string>keys;
	vector<Node*> nutCon;
	bool isleaf() const { return nutCon.empty(); }
};
bool hopLe(const string& s) {
	if (s.size() != 12) return false;
	for (char ch : s)
		if (ch < '0' || ch>'9') return false;
	return true;
}
string catKhoangTrang(const string& s) {
	size_t dau = s.find_first_not_of(" \t\r");
	if (dau == string::npos) return "";
	size_t cuoi = s.find_last_not_of(" \t\r");
	return s.substr(dau, cuoi - dau + 1);
}
int timKiem(Node* goc, const string& so) {
	Node* p = goc;
	int buoc = 0;
	while (true) {
		buoc++;
		int i = lower_bound(p->keys.begin(), p->keys.end(), so) - p->keys.begin();
		if (i < (int)p->keys.size() && p->keys[i] == so)
			return buoc;
		if (p->isleaf())
			return -buoc;
		p = p->nutCon[i];
	}
}
bool chenVao(Node* p, const string& so, string& soDayLen, Node*& nutPhai) {
	int i = lower_bound(p->keys.begin(), p->keys.end(), so) - p->keys.begin();
	if (i < (int)p->keys.size() && p->keys[i] == so)
		return false;
	if (p->isleaf())
		p->keys.insert(p->keys.begin() + i, so);
	else {
		string soGiua;
		Node* phaiCon = nullptr;
		if (!chenVao(p->nutCon[i], so, soGiua, phaiCon))
			return false;
		p->keys.insert(p->keys.begin() + i, soGiua);
		p->nutCon.insert(p->nutCon.begin() + i + 1, phaiCon);
	}
	if ((int)p->keys.size() <= MAX_KEYS)
		return false;
	int giua = p->keys.size() / 2;
	soDayLen = p->keys[giua];
	nutPhai = new Node();
	nutPhai->keys.assign(p->keys.begin() + giua + 1, p->keys.end());
	p->keys.resize(giua);
	if (!p->isleaf()) {
		nutPhai->nutCon.assign(p->nutCon.begin() + giua + 1, p->nutCon.end());
		p->nutCon.resize(giua + 1);
	}
	return true;
}
void themSo(Node*& goc, const string& so) {
	string soDayLen;
	Node* nutPhai = nullptr;
	if (chenVao(goc, so, soDayLen, nutPhai)) {
		Node* gocMoi = new Node();
		gocMoi->keys.push_back(soDayLen);
		gocMoi->nutCon = { goc,nutPhai };
		goc = gocMoi;
	}
}

int main()
{
	string A, B;
	int N, Q;
	cin >> A >> B >> N;

	Node* goc = new Node();
	for (int i = 0;i < N;i++) {
		string so;
		cin >> so;
		if (hopLe(so))
			themSo(goc, so);
	}

	cin >> Q;
	cin.ignore(numeric_limits<streamsize>::max(), '\n');

	for (int i = 0;i < Q;i++) {
		string dong;
		getline(cin, dong);
		string so = catKhoangTrang(dong);

		if (!hopLe(so))
			cout << "INVALID\n";
		else
			cout << timKiem(goc, so) << "\n";
	}
}