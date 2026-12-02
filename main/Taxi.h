#pragma once
#include <iostream>
#include <string>
using namespace std;

struct Taxi {
	int number;
	string brand;
	string driver;
	bool onCall;   

	Taxi(int n = 0, string b = "", string d = "", bool c = false) {
		number = n;
		brand = b;
		driver = d;
		onCall = c;
	}

	bool operator==(const Taxi& other) const { return number == other.number; }
};

inline ostream& operator<<(ostream& os, const Taxi& t) {
	os << t.number << " " << t.brand << " " << t.driver << " ";
	if (t.onCall)os << "on call";
	else os << "free";
	return os;
}