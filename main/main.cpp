#include <iostream>
#include <string>
#include "MyDList.h"
#include "Taxi.h"
using namespace std;

// показать такси 0 все, 1 только свободные, 2 только на вызове
void showTaxis(DList<Taxi>& list, int state) {
	DNode<Taxi>* p = list.getHead();
	bool found = false;
	while (p != nullptr) {
		if (state == 0 ||
			(state == 1 && p->info.onCall == false) ||
			(state == 2 && p->info.onCall == true)) {
			cout << p->info << endl;
			found = true;
		}
		p = p->next;
	}
	if (!found) {
		cout << "No taxis found" << endl;
	}
}

Taxi readTaxi() {
	int num;
	string brand, driver;
	cout << "Number: ";
	cin >> num;
	cout << "Brand: ";
	cin >> brand;
	cin.ignore();
	cout << "Driver (surname and initials): ";
	getline(cin, driver);
	return Taxi(num, brand, driver, false);
}

void setState(DList<Taxi>& list, int number, bool onCall) {
	DNode<Taxi>* p = list.search(Taxi(number));
	if (p == nullptr) cout << "Taxi " << number << " not found" << endl;
	else p->info.onCall = onCall;
}

int main() {
	DList<Taxi> onTaxi;

	onTaxi.push_back(Taxi(101, "Toyota", "Petrenko O.I.", false));
	onTaxi.push_back(Taxi(102, "Skoda", "Ivanenko V.P.", false));
	onTaxi.push_back(Taxi(103, "Renault", "Shevchenko A.M.", true));

	int choice = -1;
	int num;
	while (choice != 0) {
		cout << "\n1 - show all" << endl;
		cout << "2 - add to front" << endl;
		cout << "3 - add before taxi" << endl;
		cout << "4 - remove taxi" << endl;
		cout << "5 - taxi leaves on call" << endl;
		cout << "6 - taxi is free" << endl;
		cout << "7 - show free taxis" << endl;
		cout << "8 - show taxis on call" << endl;
		cout << "0 - exit" << endl;
		cout << "> ";
		cin >> choice;

		switch (choice) {
		case 1:
			showTaxis(onTaxi, 0);
			break;

		case 2: {
			Taxi t = readTaxi();
			if (onTaxi.search(t) != nullptr) {
				cout << "Number already exists" << endl;
			}
			else {
				onTaxi.push_front(t);
			}
			break;
		}

		case 3: {
			cout << "Insert before taxi number: ";
			cin >> num;
			Taxi t = readTaxi();
			if (onTaxi.search(t) != nullptr) {
				cout << "Number already exists" << endl;
			}
			else {
				onTaxi.insertBefore(Taxi(num), t);
			}
			break;
		}

		case 4:
			cout << "Number to remove: ";
			cin >> num;
			onTaxi.erase(Taxi(num));
			break;

		case 5:
			cout << "Taxi number: ";
			cin >> num;
			setState(onTaxi, num, true);
			break;

		case 6:
			cout << "Taxi number: ";
			cin >> num;
			setState(onTaxi, num, false);
			break;

		case 7:
			showTaxis(onTaxi, 1);
			break;

		case 8:
			showTaxis(onTaxi, 2);
			break;

		case 0:
			cout << "Bye" << endl;
			break;

		default:
			cout << "Wrong choice" << endl;
			break;
		}
	}
	return 0;
}