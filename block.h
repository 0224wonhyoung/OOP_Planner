
#pragma once
#ifndef _BLOCK_H
#define _BLOCK_H_

#include "date.h"
#include <vector>
#include "plan.h"
#include <Windows.h>

using std::vector;

class block {
private:
	date d;
	vector<plan> plans;
	short row;
	short column;
public:
	block();
	block(date, short, short);
	~block();

	void add(plan p);
	void draw();

	static void setCursorPos(int x, int y);
};


#endif