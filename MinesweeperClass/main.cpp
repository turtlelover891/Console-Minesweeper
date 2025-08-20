#include <iostream>
#include <string>
#include <random>
#include <ctime>
#include "Minesweeper.h"
using namespace std;

bool isInt(string s) {
	if ((s)[0] == '-') {
		s = (s).substr(1, (s).length());
	}
	for (char c : s) {
		if (!std::isdigit(c)) {
			return false;
		}
	}
	return !(s).empty();
}

bool getNumber(int* num, int lowerBound, int upperBound) {
	string input;
	std::cin >> input;
	if (input == "r") {
		return false;
	}
	if (input.length() > 5) {
		input = "";
	}
	while (*num < lowerBound || *num > upperBound) {
		while (!isInt(input)) {
			std::cout << "Please input a number between " << lowerBound << " and " << upperBound << ": ";
			std::cin >> input;
			if (input == "r") {
				return false;
			}
			if (input.length() > 5) {
				input = "";
			}
		}
		*num = std::stoi(input);
		input = "";
	}
	return true;
}

void reset() {
	cout << "\n\n\n\n\n\n\nRestarting...\n\n\n\n\n\n\n\n\n";
}

Minesweeper begin() {

	int boardSizex;
	int boardSizey;
	int minesAmount;

	while (true) {
		std::cout << "input the amount of rows: ";
		if (!getNumber(&boardSizey, 3, 30)) {
			reset();
			continue;
		}
		std::cout << "input the amount of columns: ";
		if (!getNumber(&boardSizex, 3, 55)) {
			reset();
			boardSizex = 0;
			continue;
		}
		std::cout << "input the amount of mines: ";
		if (!getNumber(&minesAmount, 0, boardSizex * boardSizey)) {
			reset();
			boardSizex = boardSizey = 0;
			continue;
		}
		return Minesweeper(boardSizex, boardSizey, minesAmount);
	}
}

int main()
{
	srand(time(nullptr));

	bool running = true;

	while (running) {

		Minesweeper game = begin();
		game.drawBoard();

		while (!game.gameOver) {

			int inputx = 0;
			int inputy = 0;


			std::cout << "\nX-Coordinate: ";
			if (!getNumber(&inputx, 1, game.boardSizex)) {
				break;
			}

			std::cout << "\nY-Coordinate: ";
			if (!getNumber(&inputy, 1, game.boardSizey)) {
				break;
			}

			inputx--;
			inputy--;

			if (game.firstGuess) {
				while (game.board[inputx][inputy] != 0) {
					game.regenerate();
					game = Minesweeper(game.boardSizex, game.boardSizey, game.minesAmount);
				}
				game.firstGuess = false;
			}

			game.guess(inputx, inputy);
			game.drawBoard(game.hitMine);

		}

		if (!game.gameOver) {
			reset();
			game.reset();
			continue;
		}

		game.outputMessage();

		string temp;
		cout << "Play again? (y/n): ";
		cin >> temp;
		if (temp != "y" && temp != "r") {
			running = false;
		}
		else {
			reset();
		}
	}

	return 0;
}