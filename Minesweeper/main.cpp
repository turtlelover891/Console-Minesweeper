#include <iostream>
#include <string>
#include <random>
#include <ctime>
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

template<typename T>
void deallocate(T** table, int length) {
	for (int i = 0; i < length;i++) {
		delete[] table[i];
	}
	delete[] table;
	table = NULL;
}

bool isMine(int** mines, int minesAmount, int posx, int posy) {
	for (int i = 0;i < minesAmount; i++) {
		if (mines[i][0] == posx && mines[i][1] == posy) {
			return true;
		}
	}
	return false;
}

void generateMineField(int** board, int minesAmount, int boardSizex, int boardSizey) {

	//initiates board to have all emelents 0
	for (int x = 0; x < boardSizex; x++) {
		board[x] = new int[boardSizey];
		for (int y = 0; y < boardSizey; y++) {
			board[x][y] = 0;
		}
	}

	int totalMines = 0;
	int** mines = new int* [minesAmount];

	//adds mines to board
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
	deallocate(mines, minesAmount);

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


void guess(int** board, bool** cleared, int boardSizex, int boardSizey, int inputx, int inputy) {
	cleared[inputx][inputy] = true;
	if (board[inputx][inputy] == 0) {
		for (int x = -1; x <= 1; x++) {
			if (inputx + x < 0 || inputx + x >= boardSizex) continue;
			for (int y = -1; y <= 1; y++) {
				if (inputy + y < 0 || inputy + y >= boardSizey) continue;
				if (!cleared[inputx + x][inputy + y] && board[inputx + x][inputy + y] != -1) {
					guess(board, cleared, boardSizex, boardSizey, inputx + x, inputy + y);
				}
			}
		}
	}
}

bool isWin(int** board, bool** cleared, int boardSizex, int boardSizey) {
	for (int x = 0;x < boardSizex;x++) {
		for (int y = 0; y < boardSizey; y++) {
			if (!cleared[x][y] && board[x][y] != -1) {
				return false;
			}
		}
	}
	return true;
}

void reset() {
	cout << "\n\n\n\n\n\n\nRestarting...\n\n\n\n\n\n\n\n\n";
}

void drawBoard(int** board, bool** cleared, int boardSizex, int boardSizey, bool override = false);

int main() {
	srand(time(nullptr));

	int boardSizex;
	int boardSizey;
	int minesAmount;
	bool running = true;

	while (running) {
		std::cout << "input the amount of rows: ";
		if (!getNumber(&boardSizey, 3, 30)) {
			reset();
			continue;
		}
		std::cout << "input the amount of columns : ";
		if (!getNumber(&boardSizex, 3, 55)) {
			reset();
			boardSizex = 0;
			continue;
		}
		std::cout << "input the amount of mines: ";
		if (!getNumber(&minesAmount, 0, boardSizex * boardSizey-9)) {
			reset();
			boardSizex = boardSizey = 0;
			continue;
		}


		int** board = new int* [boardSizex];
		generateMineField(board, minesAmount, boardSizex, boardSizey);

		bool** cleared = new bool* [boardSizex];
		for (int x = 0; x < boardSizex; x++) {
			cleared[x] = new bool[boardSizey];
			for (int y = 0; y < boardSizey; y++) {
				cleared[x][y] = false;
			}
		}

		drawBoard(board, cleared, boardSizex, boardSizey);

		int inputx;
		int inputy;
		bool hitMine = false;
		bool gameOver = false;
		bool firstGuess = true;

		while (!gameOver) {
			std::cout << "\nX-Coordinate: ";
			if (!getNumber(&inputx, 1, boardSizex)) {
				break;
			}
			std::cout << "\nY-Coordinate: ";
			if (!getNumber(&inputy, 1, boardSizey)) {
				break;
			}
			inputx--;
			inputy--;
			if (firstGuess) {
				while (board[inputx][inputy] != 0) {
					generateMineField(board, minesAmount, boardSizex, boardSizey);
				}
			}
			firstGuess = false;

			if (board[inputx][inputy] == -1) {
				hitMine = gameOver = true;
			}
			else {
				guess(board, cleared, boardSizex, boardSizey, inputx, inputy);
				drawBoard(board, cleared, boardSizex, boardSizey);
				if (isWin(board, cleared, boardSizex, boardSizey)) {
					gameOver = true;
				}
			}
			inputx = inputy = 0;
		}
		if (!gameOver) {
			reset();
			deallocate(board, boardSizex);
			deallocate(cleared, boardSizex);
			boardSizex = boardSizey = minesAmount = -1;
			continue;
		}
		if (hitMine) {
			drawBoard(board, cleared, boardSizex, boardSizey, true);
			std::cout << "You hit a mine!\n";
		}
		else {
			std::cout << "You win!\n\n";
		}

		deallocate(board, boardSizex);
		deallocate(cleared, boardSizex);
		boardSizex = boardSizey = minesAmount = -1;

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