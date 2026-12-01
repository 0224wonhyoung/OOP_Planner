#pragma once
#ifndef _PLAN_H_
#define _PLAN_H_

#include <string>
using std::string;

class plan {
private:
	string name;
	string date;
public:
	plan();
	plan(string, string);

	string get_name() const;
	string get_date() const;
	
	void print() const;

	friend bool operator==(const plan&, const plan&);
};


#endif