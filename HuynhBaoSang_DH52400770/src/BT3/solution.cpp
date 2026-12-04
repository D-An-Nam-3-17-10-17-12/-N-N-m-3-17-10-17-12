#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <queue>
#include <set>
using namespace std;

struct Order
{
	string id;
	long long priority;
	long long stt;

	bool operator<(const Order& other) const
	{
		if (priority != other.priority)
			return priority < other.priority;
		return stt > other.stt;
	}
};

priority_queue<Order> hangDoi;
set <string> Ma;
long long sttTiepTheo = 1;

bool laSoHopLe(const string& s)
{
	if (s.empty())
		return false;
	for (int i = 0; i < s.length(); i++)
	{
		if (s[i] < '0' || s[i] > '9')
			return false;
	}
	return true;
}

bool PriorityHopLe(const string& s)
{
	if (!laSoHopLe(s))
		return false;
	if (s.size() > 10)
		return false;
	long long v = stoll(s);
	return v >= 1 && v <= 1000000000LL;
}

vector<string> tachTu(const string& dong)
{
	vector<string> kq;
	stringstream ss(dong);
	string tu;
	while (ss >> tu)
		kq.push_back(tu);
	return kq;
}


void xulyOrder(const vector<string>& tu)
{
	if (tu.size() != 3)
	{
		cout << "INVALID\n";
		return;
	}

	string id = tu[1];
	if (id.size() > 20)
	{
		cout << "INVALID\n";
		return;
	}

	if(!PriorityHopLe(tu[2]))
	{
		cout << "INVALID\n";
		return;
	}
	long long priority = stoll(tu[2]);

	if(Ma.count(id)>0)
	{
		cout << "DUPLICATE\n";
		return;
	}
	Ma.insert(id);
	hangDoi.push({ id,priority,sttTiepTheo });
	sttTiepTheo++;
	cout << "OK\n";
}

void xulyNext(const vector<string>& tu) 
{
	if (tu.size() != 1) 
	{ 
		cout << "INVALID\n"; 
		return;
	}
	if (hangDoi.empty())
	{
		cout << "EMPTY\n";
		return;
	}
	Order o = hangDoi.top();   
	hangDoi.pop();             
	cout << o.id << " " << o.priority << "\n";
}

void xulyPeek(const vector<string>& tu) 
{
	if (tu.size() != 1) 
	{
		cout << "INVALID\n";
		return;
	}
	if (hangDoi.empty()) 
	{ 
		cout << "EMPTY\n"; 
		return; 
	}
	Order o = hangDoi.top();   
	cout << o.id << " " << o.priority << "\n";
}

void xulySize(const vector<string>& tu)
{
	if (tu.size() != 1)
	{
		cout << "INVALID\n";
		return; 
	}
	cout << hangDoi.size() << "\n";
}


int main() 
{
	int Q;
	string dong;

	getline(cin, dong);
	Q = stoi(dong);

	for (int i = 0; i < Q; i++) 
	{
		getline(cin, dong);
		if (!dong.empty() && dong.back() == '\r') 
			dong.pop_back();

		vector<string> tu = tachTu(dong);
		if (tu.empty()) 
		{
			cout << "INVALID\n"; 
			continue; 
		}
		if (tu[0] == "ORDER")   
			xulyOrder(tu);
		else if (tu[0] == "NEXT")
			xulyNext(tu);
		else if (tu[0] == "PEEK") 
			xulyPeek(tu);
		else if (tu[0] == "SIZE") 
			xulySize(tu);
		else                     
			cout << "INVALID\n";
	}
	return 0;
}