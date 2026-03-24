#pragma once
#include <iostream>
#include "Snakebody.h"

class Map
{
private:
	int length;
	int width;
public:
	int** m;
	//запрашиваем память
	Map(int l, int w) {
		length = l;
		width = w;
		m = new int* [l];
		for (int i = 0; i < l; i++) {
			m[i] = new int[w];
		}
	}
	Map() : length(0), width(0), m(nullptr) {}

	int getlength() {
		return length;
	}
	int getwidth() {
		return width;
	}

	void print() {
		std::cout << std::endl;
		for (int i = 0; i < width + 2; i++) {
			std::cout << "* ";	//рамочки
		}
		std::cout << std::endl;
		for (int i = 0; i < length; i++) {
			std::cout << '*';	//рамочки
			for (int ii = 0; ii < width; ii++) {
				if (m[i][ii] == 0)
					std::cout << "  ";
				if (m[i][ii] == 1)
					std::cout << "00";
				if (m[i][ii] == 2)
					std::cout << ". ";
				if (m[i][ii] == 3)
					std::cout << "@ ";
			}
			std::cout << " *" << std::endl;	//рамочки
		}
		for (int i = 0; i < width + 2; i++) {
			std::cout << "* ";	//рамочки
		}
		std::cout << std::endl;
	}

	void delete_snake() {
		for (int i = length - 1; i >= 0; i--) {
			for (int ii = width - 1; ii >= 0; ii--) {
				if (m[i][ii] == 1)
					m[i][ii] = 0;
			}
		}

	}

	void return_snake(const Snakebody& snake) {
		for (int i = length - 1; i >= 0; i--) {
			for (int ii = width - 1; ii >= 0; ii--) {
				std::queue<body> buf = snake.dir;
				while (buf.size() >= 1) {
					if ((buf.front().x == ii) && (buf.front().y == i)) {
						m[i][ii] = 1;
						break;
					}
					buf.pop();
				}
			}
		}
	}

	bool is_out(int x, int y) {
		if (((x >= width) || (x < 0)) || ((y >= length) || (y < 0)))
			return true;
		return false;
	}

	// очищаем память
	~Map() { 
		for (int i = 0; i < length; i++) {
			delete[] m[i];
		}
		delete[] m;
	}
	int* operator[] (int i) { return m[i]; }
	Map& operator=(const Map& other) {
		if (this != &other) {
			for (int i = 0; i < length; i++) {
				delete[] m[i];
			}
			delete[] m;

			length = other.length;
			width = other.width;
			m = new int* [length];
			for (int i = 0; i < length; i++) {
				m[i] = new int[width];
				for (int ii = 0; ii < width; ii++) {
					m[i][ii] = other.m[i][ii];
				}
			}
		}
		return *this;
	}
};

