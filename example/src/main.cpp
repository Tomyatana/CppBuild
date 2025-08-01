#include <iostream>
#include "ncurses.h"
#include "header.h"

int main(void) {
	std::cout << "Holaaaaa\n";

	initscr();

	clear();
	refresh();
	getch();

	endwin();

	std::cout << "1 + 3 = " << std::to_string(Test::add(1, 3)) << '\n';
}
