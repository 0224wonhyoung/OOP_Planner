#include "plan.h"
#include <iostream>
using std::cout;
using std::endl;
plan::plan() {
	this->name = "";
	this->date = "20200101";
}

plan::plan(string name, string date) {
	this->name = name;
	this->date = date;
}

string plan::get_name() const {
	return name;
}

string plan::get_date() const {
	return date;
}

void plan::print() const {
	cout << name << endl;
	cout << date << endl;
}

bool operator==(const plan& p1, const plan& p2) {
	if ((p1.name == p2.name) && (p1.date == p2.date) ) {
		return true;
	}
	return false;
}

