#pragma once
#include <cstdlib>
#include <ctime>
#include "Map.h"
#include "Snakebody.h"

class Snakegame
{
private:
	Map field;
	int score = 0;
	Snakebody snake;
	int apple = 0;
	bool dot = false;
public:
	Snakegame(int l, int w) {
		field = Map(l, w);
		//очищаем игровое поле
		for (int i = 0; i < l; i++) {
			for (int ii = 0; ii < w; ii++) {
				field[i][ii] = 0;
			}
		}
		snake = Snakebody(l, w);
		field.return_snake(snake); //ставим змейку на карту
	}
	void print() {
		std::cout << "\nscore: " << score << std::endl;
		field.print();
	}


	bool domove(char move) {
		field.delete_snake();
		if (move == 'w') {
			if (field.is_out(snake.get_lastx(), snake.get_lasty() - 1))
				return true;
			if ((field[snake.get_lasty() - 1][snake.get_lastx()] == 0) || (field[snake.get_lasty() - 1][snake.get_lastx()] == 1)) {
				snake.move(snake.get_lastx(), snake.get_lasty() - 1);
			}
			else if (field[snake.get_lasty() - 1][snake.get_lastx()] == 2) {
				snake.eat(snake.get_lastx(), snake.get_lasty() - 1);
				dot = false;
				score++;
			}
			else {
				snake.eat(snake.get_lastx(), snake.get_lasty() - 1);
				apple = 0;
				score += 10;
			}
		}
		else if (move == 'd') {
			if (field.is_out(snake.get_lastx() + 1, snake.get_lasty()))
				return true;
			if ((field[snake.get_lasty()][snake.get_lastx() + 1] == 0) || (field[snake.get_lasty()][snake.get_lastx() + 1] == 1)) {
				snake.move(snake.get_lastx() + 1, snake.get_lasty());
			}
			else if (field[snake.get_lasty()][snake.get_lastx() + 1] == 2) {
				snake.eat(snake.get_lastx() + 1, snake.get_lasty());
				dot = false;
				score++;
			}
			else {
				snake.eat(snake.get_lastx() + 1, snake.get_lasty());
				apple = 0;
				score += 10;
			}
		}
		else if (move == 's') {
			if (field.is_out(snake.get_lastx(), snake.get_lasty() + 1))
				return true;
			if ((field[snake.get_lasty() + 1][snake.get_lastx()] == 0) || (field[snake.get_lasty() + 1][snake.get_lastx()] == 1)) {
				snake.move(snake.get_lastx(), snake.get_lasty() + 1);
			}
			else if (field[snake.get_lasty() + 1][snake.get_lastx()] == 2) {
				snake.eat(snake.get_lastx(), snake.get_lasty() + 1);
				dot = false;
				score++;
			} else {
				snake.eat(snake.get_lastx(), snake.get_lasty() + 1);
				apple = 0;
				score += 10;
			}
		}
		else {
			if (field.is_out(snake.get_lastx() - 1, snake.get_lasty()))
				return true;
			if ((field[snake.get_lasty()][snake.get_lastx() - 1] == 0) || (field[snake.get_lasty()][snake.get_lastx() - 1] == 1)) {
				snake.move(snake.get_lastx() - 1, snake.get_lasty());
			}
			else if (field[snake.get_lasty()][snake.get_lastx() - 1] == 2) {
				snake.eat(snake.get_lastx() - 1, snake.get_lasty());
				dot = false;
				score++;
			}
			else {
				snake.eat(snake.get_lastx() - 1, snake.get_lasty());
				apple = 0;
				score += 10;
			}
		}
		field.return_snake(snake);
		return snake.is_eaten();
	}

	void get_food() {
		int x = 1, y = 1;
		srand(time(0));
		if (!(dot)) {
			do {
				x = rand() % field.getwidth();
				y = rand() % field.getlength();
			} while (field[y][x] != 0);
			field[y][x] = 2;
			dot = true;
		}
		if ((apple <= 0) && (rand() % 7 == 1)) {
			do {
				x = rand() % field.getwidth();
				y = rand() % field.getlength();
			} while (field[y][x] != 0);
			field[y][x] = 3;
			apple = 14;
		}
		else
		{
			apple--;
			if (apple <= 0) {
				for (int i = field.getlength() - 1; i >= 0; i--) {
					for (int ii = field.getwidth() - 1; ii >= 0; ii--) {
						if (field[i][ii] == 3)
							field[i][ii] = 0;
					}
				}
			}
		}
	}
};

