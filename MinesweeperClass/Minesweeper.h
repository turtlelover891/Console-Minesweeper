#pragma once
#include <iostream>
#include <random>
class Minesweeper
{
	public:
		int boardSizex;
		int boardSizey;
		int minesAmount;
		bool hitMine = false;
		bool gameOver = false;
		bool firstGuess = true;
		int** board;
		bool** cleared;

		Minesweeper(int boardX, int boardY, int minesAmount);

		void clear(int inputx, int inputy);

		void guess(int inputx, int inputy);

		bool isWin();

		void drawBoard(bool override = false);

		void reset();

		void regenerate();

		void outputMessage();

	private:
		bool isMine(int** mines, int minesAmount, int posx, int posy);

		void deallocate();
};

