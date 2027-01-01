#include "Search.h"

int Search::search(const Board& board, int depth) const{
	if (depth == 0) { return evaluator.evaluate(board); }

	Color sideToMove = board.getSideToMove();
	std::vector<Move> legalMoves = moveGen.getLegalMoves(board, sideToMove);

	if (legalMoves.empty()) {	
		//Check mate
		if (moveGen.isKingAttacked(board, sideToMove)) {
			return sideToMove == WHITE ? -100000 : 100000;
		}
		else {
			//if not checkmate its stalemate
			return 0;
		}

	}

	int best = sideToMove == WHITE ? -1000000 : 1000000;

	for (Move move: legalMoves) {
		Board tempBoard = board;
		tempBoard.makeMove(move);
		int score = search(tempBoard, depth - 1);
		best = sideToMove == WHITE ? std::max(best, score) : std::min(best, score);
	}

	return best;
}