#pragma once
#ifndef _PLANNER_H_
#define _PLANNER_H_

#include "plan.h"
#include "date.h"
#include "block.h"
#include <vector>
#include <algorithm>

using std::vector;
using std::sort;

class planner {
private:
	vector<plan> plans;
	string file_name;
	date tempDate;
public:
	short cursorY;
	planner();
	planner(string);
	~planner();

	//date get_tempDate() const;
	void set_tempDate(date);

	void add(plan);
	void del(string, string);
	void save(); 
	void sort_date();
	void print_month();
	void print();
	

	static int week_date(string);
	static int week_date(date);
	static string current_date();
	static int num_day(date);
	static date str2date(string);
};


#endif