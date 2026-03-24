#include <iostream>
#include "Snakegame.h"

int main()
{
    srand(time(0));
    Snakegame game(10, 10);
    char c = 'a';
    do {
        system("cls");
        game.get_food();
        std::cout << "press w a s d to move, or x to exit\n";
        game.print();
        std::cin >> c;
        if (game.domove(c))
            break;
    } while (c != 'x');
}

