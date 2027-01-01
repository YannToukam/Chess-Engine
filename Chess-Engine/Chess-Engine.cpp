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
	board.setStartingPositions();
	//board.setBitboard(WHITE, KING, 1ULL << 4);
	//board.setBitboard(BLACK, ROOK, 1ULL << 12);


	MoveGenerator moveGen = MoveGenerator();
	//uint64_t pushes = moveGen.singlePushPawn(board, Color::WHITE);
	std::vector<Move> moves = moveGen.getPossibleMoves(board, WHITE);
	//board.makeMove(Move{ 13, 21, PAWN }); // white e2 to e4
	//board.makeMove(Move{ 52, 36, PAWN }); // black d7 to d5
	//board.makeMove(Move{ 14, 30, PAWN }); // white takes on d5
	//board.makeMove(Move{ 59, 31, QUEEN }); // white takes on d5
	//bool isAttacked = moveGen.isSquareAttacked(board, 4, BLACK);
	//cout << isAttacked << endl;
	//std::vector<Move> legalMoves = moveGen.getLegalMoves(board, WHITE);
	//cout << legalMoves.size() << endl;
	uint64_t total = moveGen.perft(board, 6);
	cout << total << endl;

	//board.printBitboard();
}
