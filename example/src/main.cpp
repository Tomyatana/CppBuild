#include <iostream>
#include "ncurses.h"

int main(void) {
	std::cout << "Holaaaaa\n";

	initscr();

	clear();
	refresh();
	getch();

	endwin();
}
