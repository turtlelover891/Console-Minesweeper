#include <iostream>

void drawBoard(int** board, bool** cleared, int boardSizex, int boardSizey, bool override) {
	std::cout << "\n\n";
	//prints x tens place
	std::cout << "    ";
	for (int x = 1; x <= boardSizex; x++) {
		if (x / 10 == 0) std::cout << "  ";
		else std::cout << " " << x / 10;
	}

	//prints x ones place
	std::cout << "\n    ";
	for (int x = 1; x <= boardSizex; x++) {
		std::cout << ' ' << x % 10;
	}

	//prints the actual board and the y values
	std::cout << "\n   +";
	for (int i = 0; i < boardSizex; i++) {
		std::cout << "--";
	}
	std::cout << "-+\n";
	for (int y = boardSizey - 1; y >= 0; y--) {
		if (y + 1 < 10) std::cout << ' ';
		std::cout << y + 1 << " | ";
		for (int x = 0; x < boardSizex; x++) {
			if (cleared[x][y] || override) {
				if (board[x][y] == -1) {
					std::cout << ". ";
				}
				else {
					if (board[x][y] == 0) std::cout << "  ";
					else std::cout << board[x][y] << " ";
				}
			}
			else {
				std::cout << "# ";
			}
		}
		std::cout << "| " << y + 1 << '\n';
	}
	std::cout << "   +";
	for (int i = 0; i < boardSizex; i++) {
		std::cout << "--";
	}

	//prints x ones place
	std::cout << "-+\n    ";
	for (int x = 1; x <= boardSizex; x++) {
		std::cout << ' ' << x % 10;
	}

	//prints x tens place
	std::cout << "\n    ";
	for (int x = 1; x <= boardSizex; x++) {
		if (x / 10 == 0) std::cout << "  ";
		else std::cout << ' ' << x / 10;
	}
	std::cout << "\n\n";
}