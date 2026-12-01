#include "planner.h"
#include <iostream>
#include <fstream>
#include <time.h>

#pragma warning(disable : 4996)

using namespace std;

bool compDate(date d1, date d2) {
	if ((d1.year == d2.year) && (d1.month == d2.month) && (d1.day == d2.day)) {
		return true;
	}
	return false;
}

planner::planner() {
	cursorY = 0;
	tempDate = str2date(current_date());

	this->file_name = "plandata.txt";
	string line;
	string delimiter = "|";
	ifstream planDataFile("plandata.txt");
	if (planDataFile.is_open()) {
		// 한줄씩 읽기
		while (getline(planDataFile, line)) {
			int i = 0;
			size_t pos = 0;
			string token[2];
			bool success = true;
			// 한줄을 delimiter(구분자) 기준으로 나누기
			while ((pos = line.find(delimiter)) != string::npos) {
				if (i > 1) { success = false;  break; }
				token[i] = line.substr(0, pos);
				line.erase(0, pos + delimiter.length());
				i++;
			}
			if (i == 1) {
				token[1] = line;
			}
			if (success) {
				add(plan(token[0], token[1]));
			}
		}
	}
	planDataFile.close();
	cout << "data loaded" <<endl;
}

planner::planner(string file_name) {
	// Don't need now
}

planner::~planner() {
	plans.clear();
}

void planner::add(plan p) {
	plans.push_back(p);
	sort_date();
}

void planner::del(string name, string date) {
	plan temp(name, date);
	vector<plan>::iterator p;
	p = find(plans.begin(), plans.end(), temp);
	if (p != plans.end()) {
		plans.erase(p);
	}	
}

void planner::save() {
	//TODO
	ofstream planDataFile;
	planDataFile.open(file_name, ios::out | ios::trunc);
	for (int i = 0; i < plans.size(); i++) {
		planDataFile << plans[i].get_name() + "|" + plans[i].get_date() + "\n";
	}
	planDataFile.close();
}

void planner::sort_date() {
	sort(plans.begin(), plans.end(), [](plan const& p1, plan const& p2) -> bool {return ((plan)p1).get_date() < ((plan)p2).get_date(); });
}

void planner::set_tempDate(date d) {
	this->tempDate = d;
}

void planner::print_month() {
	system("CLS");
	system("mode con cols=120 lines=45");

	date d = tempDate;

	block::setCursorPos(55, 1);
	cout << d.year << "년 " << d.month << "월" << endl;
	cout << endl;
	cout << "             일             월             화             수             목             금             토" << endl;


	int n = num_day(d);
	int row = 1;
	int column = 1;
	if (column == 0) column = 7;
	for (short i = 1; i <= n; i++) {
		if (column == 7) { row++; }

		date td = { d.year, d.month, i };
		column = week_date(td);
		if (column == 0) { column = 7; }
		block b({d.year, d.month, i}, row, column);

		//add plan
		for (int i = 0; i < plans.size(); i++) {
			if (compDate(str2date(plans[i].get_date()), td)) {
				b.add(plans[i]);
			}
		}

		//draw block
		b.draw();
	}
	cursorY = (row + 1) * 5 + 2;
	block::setCursorPos(0, cursorY);
}

void planner::print() {
	for (int i = 0; i < plans.size(); i++) {
		plans[i].print();
	}
}

int planner::week_date(string d) {
	return week_date(str2date(d));	
}

int planner::week_date(date d) {
	// using Zellar's congruence
	
	if (d.month == 1 || d.month == 2) {
		d.month += 12;
		d.year -= 1;
	}
	int year1 = d.year / 100;
	int year2 = d.year % 100;
	int h = (d.day + ((13 * (d.month + 1)) / 5) + year2 + (year2 / 4) + (year1 / 4) - (2 * year1)) % 7;
	if (h < 0) h += 7;
	return h;
}

string planner::current_date() {
	time_t now = time(0);
	struct tm tstruct;
	char buf[10];
	tstruct = *localtime(&now);
	strftime(buf, sizeof(buf), "%Y%m%d", &tstruct);
	return buf;
}

int planner::num_day(date d) {
	int num;
	switch (d.month) {
	case 1:
		num = 31;
		break;
	case 2:
		num = 28;
		break;
	case 3:
		num = 31;
		break;
	case 4:
		num = 30;
		break;
	case 5:
		num = 31;
		break;
	case 6:
		num = 30;
		break;
	case 7:
		num = 31;
		break;
	case 8:
		num = 31;
		break;
	case 9:
		num = 30;
		break;
	case 10:
		num = 31;
		break;
	case 11:
		num = 30;
		break;
	case 12:
		num = 31;
		break;
	default:
		num = 30;
		break;
	}
	if (d.month == 2) {
		if (d.year % 400 == 0) {
			num = 29;
		}
		else if (d.year % 100 == 0) {
			num = 28;
		}
		else if (d.year % 4 == 0) {
			num = 29;
		}
	}
	return num;
}

date planner::str2date(string s) {
	int month = 10 * (s[4] - 48) + (s[5] - 48);
	short year = 1000 * (s[0] - 48) + 100 * (s[1] - 48) + 10 * (s[2] - 48) + (s[3] - 48);
	short day = 10 * (s[6] - 48) + (s[7] - 48);
	date d2 = { year, month, day };
	return d2;
}