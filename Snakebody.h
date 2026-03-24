#pragma once
#include <queue>
#include "body.h"

class Snakebody
{
private:
	
public:
	std::queue<body> dir;
	Snakebody(int length, int width) {
		body a;
		a.y = length / 2;
		a.x = width / 4 + width / 2;
		dir.push(a);
	}

	Snakebody() {
		body a;
		a.y = 1;
		a.x = 1;
		dir.push(a);
	}

	void move(int x, int y) {
		body a;
		a.x = x;
		a.y = y;
		dir.push(a);
		dir.pop();
	}

	void eat(int x, int y) {
		body a;
		a.x = x;
		a.y = y;
		dir.push(a);
	}
	bool is_eaten() {
		std::queue<body> buf = dir;
		body b = buf.back();
		while (buf.size() > 1) {
			if ((buf.front() == b)) {
				return true;
			}
			buf.pop();
		}
		return false;
	}

	int get_lastx() {
		return dir.back().x;
	}

	int get_lasty() {
		return dir.back().y;
	}

	Snakebody& operator=(const Snakebody& other) {
		this->dir = other.dir;
		return *this;
	}
};

