#include "block.h"
#include "planner.h"

#include <iostream>
using std::cout;
using std::endl;


block::block() {
	d = { 2000, 3, 1 };
	row = 1;
	column = planner::week_date(d);
	if (column == 0) column = 7;
}

block::block(date d1, short row, short column) {
	d = d1;
	this->row = row;
	this->column = column;
}

block::~block() {
	plans.clear();
}

void block::add(plan p) {
	plans.push_back(p);
	//TODO
}

void block::setCursorPos(int x, int y) {
	COORD coord = { (short)x, (short)y };
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void block::draw() {	
	setCursorPos(column * 15 - 8, row * 5);
	if (column == 1) {
		SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), BACKGROUND_RED);
	}
	else if (column % 2 == 0) {
		SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), BACKGROUND_BLUE | BACKGROUND_GREEN | BACKGROUND_RED);
	}
	else if (column == 3 || column == 5) {
		SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), BACKGROUND_GREEN | BACKGROUND_RED);
	}
	else {
		SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), BACKGROUND_BLUE);
	}
	printf(" %2d            ", d.day);
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED);

	for (int i = 0; i < plans.size(); i++) {
		if (i == 3) {			
			break;
		}
		setCursorPos(column * 15 - 8, row * 5 + i+1);
		cout << "[" << i + 1 << "] " << plans[i].get_name() << endl;
	}
	if (plans.size() > 3) {
		setCursorPos(column * 15 - 8, row * 5 + 4);
		cout << " ... ";
	}
}

