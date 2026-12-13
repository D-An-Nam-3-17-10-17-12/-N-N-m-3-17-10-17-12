#include <iostream>
#include <string>
#include <deque>
#include <vector>
#include <sstream>
#include <unordered_map>
#include <unordered_set>
#include <limits>
#include <algorithm>
#include <cctype>
using namespace std;

const int dodaida = 20;
const long long soluongtoida = 1000000000;

struct lothang {
	string malo;
	long long soluong;
};

struct khohang {
	deque<lothang> danhsachlo;
	long long tongton = 0;
};

unordered_map<string, khohang> danhsachkho;
unordered_set<string> malodadung;

bool kiemtramasku(string ma) {
	if (ma.empty()) {
		return false;
	}
	if (ma.size() > dodaida) {
		return false;
	}
	return true;
}

bool kiemtrasoluong(string noidung, long long &soluong) {
	if (noidung.empty()){
		return false;
	} 
	long long giatri = 0;
	for (char kitu : noidung) {
		if (!isdigit((unsigned char)kitu)) {
			return false;
		}
		giatri = giatri * 10 + (kitu - '0');
		if (giatri > soluongtoida){
			return false;
		} 
	}
	if (giatri < 1) {
		return false;
	}
	soluong = giatri;
	return true;
}

void themlot(string sku, string lot, long long qty) {
	if (malodadung.count(lot)) {
		cout << "DUPLICATE_LOT" << endl;
		return;
	}
	malodadung.insert(lot);
	lothang lo;
	lo.malo = lot;
	lo.soluong = qty;
	danhsachkho[sku].danhsachlo.push_back(lo);
	danhsachkho[sku].tongton += qty;
	cout << "OK" << endl;
}

void xuatlot(string sku, long long qty) {
	auto it = danhsachkho.find(sku);
	long long dangco = 0;
	if (it != danhsachkho.end()) {
		dangco = it->second.tongton;
	}
	if (dangco < qty) {
		cout << "NOT_ENOUGH " << dangco << endl;
		return;
	}
	long long canlay = qty;
	bool dautien = true;
	while (canlay > 0) {
		lothang &lo = it->second.danhsachlo.front();
		long long lay = min(canlay, lo.soluong);
		if (!dautien){
			cout << " ";
		} 
		dautien = false;
		cout << lo.malo << ":" << lay;
		lo.soluong -= lay;
		it->second.tongton -= lay;
		canlay -= lay;
		if (lo.soluong == 0) {
			it->second.danhsachlo.pop_front();
		}
	}
	cout << endl;
}

long long xemtondon(string sku) {
	auto it = danhsachkho.find(sku);
	if (it == danhsachkho.end()) {
		return 0;
	}
	return it->second.tongton;
}

int main() {
	int Q;
	cin >> Q;
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	string dong;
	while (Q--) {
		getline(cin, dong);
		istringstream luong(dong);
		vector<string> thamso;
		string tu;
		while (luong >> tu) {
			thamso.push_back(tu);
		}
		if (thamso.empty()) {
			cout << "INVALID" << endl;
			continue;
		}
		string lenh = thamso[0];
		long long qty;
		if (lenh == "IMPORT") {
			if (thamso.size() != 4 ||
				!kiemtramasku(thamso[1]) ||
				!kiemtramasku(thamso[2]) ||
				!kiemtrasoluong(thamso[3], qty)) {
				cout << "INVALID" << endl;
				continue;
			}
			themlot(thamso[1], thamso[2], qty);
		}
		else if (lenh == "EXPORT") {
			if (thamso.size() != 3 ||
				!kiemtramasku(thamso[1]) ||
				!kiemtrasoluong(thamso[2], qty)) {
				cout << "INVALID" << endl;
				continue;
			}
			xuatlot(thamso[1], qty);
		}
		else if (lenh == "STOCK") {
			if (thamso.size() != 2 || !kiemtramasku(thamso[1])) {
				cout << "INVALID" << endl;
				continue;
			}
			cout << xemtondon(thamso[1]) << endl;
		}
		else {
			cout << "INVALID" << endl;
		}
	}

	return 0;
}
