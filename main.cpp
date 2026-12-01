#include "planner.h"
#include <iostream>
#include <stdio.h>

using std::cout;
using std::cin;
using std::stoi;

class Greeter {
private:
	planner p;
public:
	Greeter() {
		p.print_month();
		//setCursor();
		mainMenu();
	}

	void setCursor() {
		block::setCursorPos(0, p.cursorY);
	}

	void clearGreeter() {
		for (int i = 0; i < 6; i++) {
			block::setCursorPos(0, p.cursorY + i);
			printf("%c[2K", 27);
		}
		setCursor();
	}

	void mainMenu() {
		clearGreeter();
		int k;
		cout << "1. Add\n";
		cout << "2. Delete\n";
		cout << "3. Save\n";
		cout << "4. Goto\n";
		cout << "0. Exit\n";
		cout << "> ";
		cin >> k;
		clearGreeter();
		switch (k) {
		case 1:
			addMenu();
			break;
		case 2:
			deleteMenu();
			break;
		case 3:
			p.save();
			mainMenu();
			break;
		case 4:
			gotoMenu();
			break;
		default:
			exit(0);
		}
	}

	void addMenu() {
		string s1, s2;
		cout << "Name? ";
		cin >> s1;
		while (s2.length() != 8) {
			cout << "Date?(yyyymmdd) ";
			cin >> s2;
		}
		p.add(plan(s1, s2));
		p.print_month();
		mainMenu();
	}

	void deleteMenu() {
		string s1, s2;
		cout << "Name? ";
		cin >> s1;
		while (s2.length() != 8) {
			cout << "Date?(yyyymmdd) ";
			cin >> s2;
		}
		p.del(s1, s2);
		p.print_month();
		mainMenu();
	}

	void gotoMenu() {
		string s1, s2;
		while (s1.length() != 4) {
			cout << "Year?(yyyy) ";
			cin >> s1;
		}
		short m = 0;
		while (m < 1 || m > 12) {
			cout << "Month? ";
			cin >> s2;
			m = stoi(s2);
		}
		p.set_tempDate(date{ stoi(s1), m, 1 });
		p.print_month();
		mainMenu();
	}

};
int main() {
	
	Greeter g;
	

}