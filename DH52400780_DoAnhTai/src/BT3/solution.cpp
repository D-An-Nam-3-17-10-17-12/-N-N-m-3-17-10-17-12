#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <queue>
#include <unordered_map>
#include <unordered_set>
using namespace std;

struct Don
{
	string id;
	long long muc;
	long long thuTu;
};
struct SoSanh
{
	bool operator()(const Don& a, const Don& b)const {
		if (a.muc != b.muc)
			return a.muc < b.muc;
		return a.thuTu > b.thuTu;
	}
};
bool laSo(const string& s, long long& out) {
	if (s.empty() || s.size() > 10) return false;
	for (char ch : s)
		if (ch < '0' || ch>'9') return false;
	out = stoll(s);
	return out > 0 && out <= 1000000000LL;
}
int main() {

	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int Q = 0;
	while (true) {
		string first;
		if (!getline(cin, first)) return 0;
		stringstream ss(first);
		string tok, extra;
		long long v;
		if ((ss >> tok) && !(ss >> extra) && laSo(tok, v) && v <= 100000) {
			Q = (int)v;
			break;
		}
		cout << "INVALID\n";
	}

	priority_queue<Don, vector<Don>, SoSanh> pq;
	unordered_set<string> daDung;
	long long dem = 0;

	for (int t = 0;t < Q;t++) {
		string line;
		getline(cin, line);
		stringstream ss(line);
		vector<string> tokens;
		string tok;
		while (ss >> tok) tokens.push_back(tok);
		
		if (tokens.empty()) {
			cout << "INVALID\n";
			continue;
		}
		if (tokens[0] == "ORDER") {
			long long priority;
			if (tokens.size() != 3 || tokens[1].size() > 20 || !laSo(tokens[2], priority)) {
				cout << "INVALID\n";
				continue;
			}
			string id = tokens[1];
			if (daDung.count(id))
				cout << "DUPLICATE\n";
			else {
				daDung.insert(id);
				pq.push({ id,priority,dem++ });
				cout << "OK\n";
			}
		}
		else if (tokens[0] == "NEXT") {
			if (tokens.size() != 1) {
				cout << "INVALID\n";
				continue;
			}
			if (pq.empty())
				cout << "EMPTY\n";
			else {
				cout << pq.top().id << " " << pq.top().muc << "\n";
				pq.pop();
			}
		}
		else if (tokens[0] == "PEEK") {
			if (tokens.size() != 1) {
				cout << "INVALID\n";
				continue;
			}
			if (pq.empty())
				cout << "EMPTY\n";
			else
				cout << pq.top().id << " " << pq.top().muc << "\n";
		}
		else if (tokens[0] == "SIZE") {
			if (tokens.size() != 1) {
				cout << "INVALID\n";
				continue;
			}
			cout << pq.size() << "\n";
		}
		else
			cout << "INVALID\n";
	}
	return 0;
}