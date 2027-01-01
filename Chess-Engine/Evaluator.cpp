#include "Evaluator.h"



int Evaluator::evaluate(const Board& board) const{

	int score = 0;

	for (PieceType piece: allPieceTypes) {

		//counts score of WHITE
		uint64_t whitePieceBitboard = board.getBitboard(WHITE, piece);
		int whiteNumPiecesInBitboard = std::popcount(whitePieceBitboard);
		int whiteValueBitboard = whiteNumPiecesInBitboard * piecePoints[piece];

		score += whiteValueBitboard;

		// substract with points of black to get game score
		uint64_t blackPieceBitboard = board.getBitboard(BLACK, piece);
		int blackNumPiecesInBitboard = std::popcount(blackPieceBitboard);
		int blackValueBitboard = blackNumPiecesInBitboard * piecePoints[piece];

		score -= blackValueBitboard;
	}

	return score;
}






