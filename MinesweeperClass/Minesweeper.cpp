#pragma once
#include "Minesweeper.h"
#include <iostream>
#include <random>

//constructor
Minesweeper::Minesweeper(int boardX, int boardY, int minesCount) {
	boardSizex = boardX;
	boardSizey = boardY;
	minesAmount = minesCount;
	board = new int* [boardSizex];
	cleared = new bool* [boardSizex];

	int** mines = new int* [minesAmount];
	int totalMines = 0;

	//initiates board to have all emelents 0
	for (int x = 0; x < boardSizex; x++) {
		board[x] = new int[boardSizey];
		cleared[x] = new bool[boardSizey];
		for (int y = 0; y < boardSizey; y++) {
			board[x][y] = 0;
			cleared[x][y] = false;
		}
	}

	//adds mines to the board
	while (totalMines < minesAmount) {
		int minex = rand() % boardSizex;
		int miney = rand() % boardSizey;
		if (!isMine(mines, totalMines, minex, miney)) {
			mines[totalMines] = new int[2];
			mines[totalMines][0] = minex;
			mines[totalMines][1] = miney;
			totalMines++;
			board[minex][miney] = -1;
		}
	}

	//deallocates mines
	for (int i = 0; i < minesAmount;i++) {
		delete[] mines[i];
	}
	delete[] mines;
	mines = NULL;

	//sets each cell to the amount of mines around it
	for (int x = 0; x < boardSizex; x++) {
		for (int y = 0; y < boardSizey; y++) {
			for (int i = -1; i < 2; i++) {
				if (board[x][y] == -1) {
					continue;
				}
				if (i + x < 0 || i + x >= boardSizex) {
					continue;
				}
				for (int j = -1; j < 2; j++) {
					if (j + y < 0 || j + y >= boardSizey) {
						continue;
					}
					if (board[x + i][y + j] == -1) {
						board[x][y]++;
					}
				}
			}
		}
	}
}

void Minesweeper::clear(int inputx, int inputy) {
	cleared[inputx][inputy] = true;
	if (board[inputx][inputy] == 0) {
		for (int x = -1; x <= 1; x++) {
			if (inputx + x < 0 || inputx + x >= boardSizex) continue;
			for (int y = -1; y <= 1; y++) {
				if (inputy + y < 0 || inputy + y >= boardSizey) continue;
				if (!cleared[inputx + x][inputy + y] && board[inputx + x][inputy + y] != -1) {
					clear(inputx + x, inputy + y);
				}
			}
		}
	}
}

//make a guess with an input
void Minesweeper::guess(int inputx, int inputy) {
	if (board[inputx][inputy] == -1) {
		hitMine = gameOver = true;

	}
	else {
		clear(inputx, inputy);
		if (isWin()) {
			gameOver = true;
		}
	}
}

//check is the board is successfully cleared
bool Minesweeper::isWin() {
	for (int x = 0;x < boardSizex;x++) {
		for (int y = 0; y < boardSizey; y++) {
			if (!cleared[x][y] && board[x][y] != -1) {
				return false;
			}
		}
	}
	return true;
}

//print the board for the console
void Minesweeper::drawBoard(bool override) {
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

//resets the board
void Minesweeper::reset() {
	regenerate();
	boardSizex = 0;
	boardSizey = 0;
	minesAmount = -1;
}

//regrenerates the board
void Minesweeper::regenerate() {
	deallocate();
	hitMine = false;
	gameOver = false;
	firstGuess = true;
}

void Minesweeper::outputMessage() {
	if (hitMine) {
		std::cout << "You hit a mine!\n\n";
	}
	else {
		std::cout << "You win!\n\n";
	}
}

//checks if a given x-y coordinate is a mine
bool Minesweeper::isMine(int** mines, int minesAmount, int posx, int posy) {
	for (int i = 0;i < minesAmount; i++) {
		if (mines[i][0] == posx && mines[i][1] == posy) {
			return true;
		}
	}
	return false;
}

//deallocates the game
void Minesweeper::deallocate() {

	//deallocates board
	for (int i = 0; i < boardSizex;i++) {
		delete[] board[i];
	}
	delete[] board;
	board = NULL;

	//deallocated cleared
	for (int i = 0; i < boardSizex;i++) {
		delete[] cleared[i];
	}
	delete[] cleared;
	cleared = NULL;
}
