// Chess-Engine.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include "Board.h"
#include "MoveGenerator.h"
#include "Move.h"
#include "types.h"

using namespace std;

int main()
{
	Board board = Board();
	//board.setStartingPositions();
	board.setBitboard(WHITE, KING, 1ULL << 4);
	board.setBitboard(BLACK, KING, 1ULL << 14);


	MoveGenerator moveGen = MoveGenerator();
	//uint64_t pushes = moveGen.singlePushPawn(board, Color::WHITE);
	//std::vector<Move> moves = moveGen.getPossibleMoves(board, WHITE);
	//board.makeMove(Move{ 12, 28, PAWN }); // white e2 to e4
	//board.makeMove(Move{ 51, 35, PAWN }); // black d7 to d5
	//board.makeMove(Move{ 28, 35, PAWN }); // white takes on d5
	bool isAttacked = moveGen.isSquareAttacked(board, 4, BLACK);
	cout << isAttacked << endl;

	board.printBitboard();
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
