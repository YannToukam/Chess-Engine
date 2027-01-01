// Chess-Engine.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include "Board.h"
#include "MoveGenerator.h"
#include "Move.h"
#include "types.h"
#include "Evaluator.h"
#include "Search.h"

using namespace std;
//Create the search class that will evaluate every position for black and white and keep the best for each one
// as white, for each move : 
// 1. I make the white move; 2. I simulate everysingle possible black answers and evaluate them, i keep the one with the highest score
// same thing for black

int main()
{
	Board board = Board();
	board.setStartingPositions();
	//board.setBitboard(WHITE, KING, 1ULL << 4);
	//board.setBitboard(WHITE, ROOK, 1ULL << 0);

	//board.setBitboard(BLACK, KING, 1ULL << 49);
	//board.setBitboard(BLACK, QUEEN, 1ULL << 56);


	MoveGenerator moveGen = MoveGenerator();
	Evaluator evaluator = Evaluator();
	Search search = Search();
	//uint64_t pushes = moveGen.singlePushPawn(board, Color::WHITE);
	//std::vector<Move> moves = moveGen.getPossibleMoves(board, WHITE);
	board.makeMove(Move{ 13, 21, PAWN }); // white e2 to e4
	board.makeMove(Move{ 52, 36, PAWN }); // black d7 to d5
	board.makeMove(Move{ 14, 30, PAWN }); // white takes on d5
	//board.makeMove(Move{ 59, 31, QUEEN }); // white takes on d5
	//bool isAttacked = moveGen.isSquareAttacked(board, 4, BLACK);
	//cout << isAttacked << endl;
	//std::vector<Move> legalMoves = moveGen.getLegalMoves(board, WHITE);
	//cout << legalMoves.size() << endl;
	//uint64_t total = moveGen.perft(board, 6);
	int best = search.search(board, 2);
	cout << best << endl;

	//cout << evaluator.evaluate(board);

	board.printBitboard();
}
