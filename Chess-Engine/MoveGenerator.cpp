#include "MoveGenerator.h"



uint64_t MoveGenerator::rayGenerator(const Direction direction, const uint64_t pieceBit, const uint64_t friendOccupied, const uint64_t enemyOccupied) const {

	uint64_t nextRayTile = rayDirection(direction, pieceBit);
	uint64_t validMoves = 0;

	while (nextRayTile != 0) /*if the ray gives 0 it means we're out the board so we stop*/ {
		// if the slide is occupied by a friendly piece we stop
		if (nextRayTile & friendOccupied) { break; }

		else if (nextRayTile & enemyOccupied) {
			validMoves |= nextRayTile; // we add the new diagonal slide to the valid moves
			break; // the slide is occupied by an enemy piece, we add it to the valid moves and stop
		}
		else {
			validMoves |= nextRayTile; // we add the new ray tile to the valid moves, the square is empty so we can continue sliding
		}
		nextRayTile = rayDirection(direction, nextRayTile); //calculate the next ray cell
	}

	return validMoves;
}

uint64_t MoveGenerator::allRayMoves(const Board& board, const Color color, const PieceType pieceType, const Direction* directionVector, const size_t numDirections, uint64_t piecePosition) const {
	uint64_t validMoves = 0;
	uint64_t friendOccupied = board.sameColorOccupied(color);
	uint64_t enemyOccupied = board.differentColorOccupied(color);

	while (piecePosition != 0) {
		uint64_t lowestBit = piecePosition & (~piecePosition + 1);
		for (size_t i = 0; i < numDirections; ++i) {
			validMoves |= rayGenerator(directionVector[i], lowestBit, friendOccupied, enemyOccupied);
		}
		piecePosition &= piecePosition - 1; // Remove the lowest set bit
	}
	return validMoves;
}

uint64_t MoveGenerator::rayDirection(Direction direction, uint64_t previousStep) const {

	switch (direction) {
		
	case Direction::NORTH:
		return (previousStep << 8);
	case Direction::SOUTH:
		return (previousStep >> 8);
	case Direction::EAST:
		return ((previousStep & notHFile) << 1);
	case Direction::WEST:
		return ((previousStep & notAFile) >> 1);
	case Direction::NORTHEAST:
		return ((previousStep & notHFile) << 9);
	case Direction::NORTHWEST:
		return ((previousStep & notAFile) << 7);
	case Direction::SOUTHEAST:
		return ((previousStep & notHFile) >> 7);
	case Direction::SOUTHWEST:
		return ((previousStep & notAFile) >> 9);
	}
	return 0; // should never reach here
}

uint64_t MoveGenerator::diagonalStep(const Board& board, Color color, uint64_t piecePosition) const {
	
	uint64_t diagTopRight = (piecePosition & notHFile) << 9;
	uint64_t diagTopLeft = (piecePosition & notAFile) << 7;

	uint64_t diagBottomRight = (piecePosition & notHFile) >> 7;
	uint64_t diagBottomLeft = (piecePosition & notAFile) >> 9;

	uint64_t sameColorPieces = board.sameColorOccupied(color);
	 
	return (diagTopLeft | diagTopRight | diagBottomLeft | diagBottomRight) & ~sameColorPieces;
}

uint64_t MoveGenerator::straightStep(const Board& board, Color color, uint64_t piecePosition) const {
	uint64_t forward = piecePosition << 8;
	uint64_t backward = piecePosition >> 8;

	uint64_t right		= (piecePosition & notHFile) << 1;
	uint64_t left		= (piecePosition & notAFile) >> 1;

	uint64_t sameColorPieces = board.sameColorOccupied(color);

	return (forward | backward | right | left) & ~sameColorPieces;
}

uint64_t MoveGenerator::singlePushPawn(const Board& board, Color color, uint64_t piecePosition) const {
	uint64_t emptyCells = board.getEmptyCells();

	uint64_t singleStep = (color == Color::WHITE) ? (piecePosition << 8) : (piecePosition >> 8);
	uint64_t validSingleStep = singleStep & emptyCells;


	uint64_t doubleStep = (color == Color::WHITE) ? (validSingleStep & cRow) << 8 : (validSingleStep & fRow) >> 8;
	uint64_t validDoubleStep = doubleStep & emptyCells;

	return validSingleStep | validDoubleStep;
}

uint64_t MoveGenerator::diagonalStepPawn(const Board& board, Color color, uint64_t piecePosition) const {
	uint64_t diagTopRight = (piecePosition & notHFile) << 9;
	uint64_t diagTopLeft = (piecePosition & notAFile) << 7;
	uint64_t diagBottomRight = (piecePosition & notHFile) >> 7;
	uint64_t diagBottomLeft = (piecePosition & notAFile) >> 9;
	uint64_t enemyOccupied = board.differentColorOccupied(color);

	if (color == Color::WHITE) {
		return (diagTopLeft | diagTopRight) & enemyOccupied;
	}
	else {
		return (diagBottomLeft | diagBottomRight) & enemyOccupied;
	}
}

//===============  Perft  ================//
uint64_t MoveGenerator::perft(const Board& board, int depth) const{
	if (depth == 0) { return 1; }
	
	std::vector legalMoves = getLegalMoves(board, board.getSideToMove());
	uint64_t total = 0;

	for (Move move: legalMoves) {
		Board tempBoard = board;
		tempBoard.makeMove(move);
		total += perft(tempBoard, depth-1);
	}

	return total;
}
//=======================================//

uint64_t MoveGenerator::calculateKnightMoves(const Board& board, Color color, uint64_t piecePosition) const {

	uint64_t NNE = (piecePosition & notHFile) << 17;
	uint64_t NNO = (piecePosition & notAFile) << 15;

	uint64_t NE = (piecePosition & notGHFile) << 10;
	uint64_t NO = (piecePosition & notABFile) << 6;

	uint64_t SE = (piecePosition & notGHFile) >> 6;
	uint64_t SO = (piecePosition & notABFile) >> 10;

	uint64_t SSE = (piecePosition & notHFile) >> 15;
	uint64_t SSO = (piecePosition & notAFile) >> 17;

	uint64_t sameColorPieces = board.sameColorOccupied(color);

	return (NNE | NNO | NE | NO | SE | SO | SSE | SSO) & ~sameColorPieces;
}

std::vector<Move> MoveGenerator::getPossibleMoves(const Board& board, Color color) const {
	std::vector<Move> moves;

	addRookMoves(board, color, moves);
	addBishopMoves(board, color, moves);
	addKnightMoves(board, color, moves);
	addPawnMoves(board, color, moves);
	addQueenMoves(board, color, moves);
	addKingMoves(board, color, moves);

	return moves;
}

std::vector<Move> MoveGenerator::getLegalMoves(const Board& board, Color color) const {

	std::vector<Move> legalMoves;
	std::vector<Move> possibleMoves = getPossibleMoves(board, color);

	for (Move move: possibleMoves) {
		Board tempBoard = board;
		tempBoard.makeMove(move);

		if (!isKingAttacked(tempBoard, color)) {
			legalMoves.push_back(move);
		}
	}
	return legalMoves;
}

void MoveGenerator::addMoves(int origin, uint64_t destinations, std::vector<Move>& moves, PieceType pieceType) const {
	while (destinations != 0) {
		uint64_t destinationBit = destinations & (~destinations + 1);
		//convert the bitboard of the destination into a cell position in the chess board
		int to = std::countr_zero(destinationBit);
		moves.push_back(Move{ origin, to, pieceType });
		destinations &= destinations - 1;
	}
}

void MoveGenerator::addRookMoves(const Board& board, Color color, std::vector<Move>& moves) const{
	uint64_t rooks = board.getBitboard(color, ROOK);

	while (rooks != 0) {
		uint64_t pieceOrigin = rooks & (~rooks + 1);
		int pieceBoardNumber = std::countr_zero(pieceOrigin);
		uint64_t destinations = getRookMoves(board, color, pieceOrigin);
		addMoves(pieceBoardNumber, destinations, moves, ROOK);
		rooks &= rooks - 1;
	}
}

void MoveGenerator::addBishopMoves(const Board& board, Color color, std::vector<Move>& moves) const{
	uint64_t bishops = board.getBitboard(color, BISHOP);

	while (bishops != 0) {
		uint64_t pieceOrigin = bishops & (~bishops + 1);
		int pieceBoardNumber = std::countr_zero(pieceOrigin);
		uint64_t destinations = getBishopMoves(board, color, pieceOrigin);
		addMoves(pieceBoardNumber, destinations, moves, BISHOP);
		bishops &= bishops - 1;
	}
}

void MoveGenerator::addQueenMoves(const Board& board, Color color, std::vector<Move>& moves) const {
	uint64_t queen = board.getBitboard(color, QUEEN);

	while (queen != 0) {
		uint64_t pieceOrigin = queen & (~queen + 1);
		int pieceBoardNumber = std::countr_zero(pieceOrigin);
		uint64_t destinations = getQueenMoves(board, color, pieceOrigin);
		addMoves(pieceBoardNumber, destinations, moves, QUEEN);
		queen &= queen - 1;
	}
}

void MoveGenerator::addKingMoves(const Board& board, Color color, std::vector<Move>& moves) const {
	uint64_t king = board.getBitboard(color, KING);
	
	uint64_t pieceOrigin = king & (~king + 1);
	int pieceBoardNumber = std::countr_zero(pieceOrigin);
	uint64_t destinations = getKingMoves(board, color, pieceOrigin);
	addMoves(pieceBoardNumber, destinations, moves, KING);
	
}

void MoveGenerator::addPawnMoves(const Board& board, Color color, std::vector<Move>& moves) const {

	uint64_t pawns = board.getBitboard(color, PAWN);

	while (pawns != 0) {
		uint64_t pieceOrigin = pawns & (~pawns + 1);
		int pieceBoardNumber = std::countr_zero(pieceOrigin);
		uint64_t destinations = getPawnMoves(board, color, pieceOrigin);
		addMoves(pieceBoardNumber, destinations, moves, PAWN);
		pawns &= pawns - 1;
	}
}

void MoveGenerator::addKnightMoves(const Board& board, Color color, std::vector<Move>& moves) const {
	uint64_t knights = board.getBitboard(color, KNIGHT);

	while (knights != 0) {
		uint64_t pieceOrigin = knights & (~knights + 1);
		int pieceBoardNumber = std::countr_zero(pieceOrigin);
		uint64_t destinations = getKnightMoves(board, color, pieceOrigin);
		addMoves(pieceBoardNumber, destinations, moves, KNIGHT);
		knights &= knights - 1;
	}

}

bool MoveGenerator::isSquareAttacked(const Board& board, int square, Color attackerColor) const {
	uint64_t victimSquare = 1ULL << square;
	Color victimColor = (attackerColor == WHITE) ? BLACK : WHITE;

	uint64_t reachableRook = getRookMoves(board, victimColor, victimSquare);
	if (reachableRook & board.getBitboard(attackerColor, ROOK)) return true;

	uint64_t reachableKnight = getKnightMoves(board, victimColor, victimSquare);
	if (reachableKnight & board.getBitboard(attackerColor, KNIGHT)) return true;

	uint64_t reachableBishop = getBishopMoves(board, victimColor, victimSquare);
	if (reachableBishop & board.getBitboard(attackerColor, BISHOP)) return true;

	uint64_t reachableQueen = getQueenMoves(board, victimColor, victimSquare);
	if (reachableQueen & board.getBitboard(attackerColor, QUEEN)) return true;

	uint64_t reachableKing = getKingMoves(board, victimColor, victimSquare);
	if (reachableKing & board.getBitboard(attackerColor, KING)) return true;

	uint64_t reachablePawn = getPawnMoves(board, victimColor, victimSquare);
	if (reachablePawn & board.getBitboard(attackerColor, PAWN)) return true;

	return false;

}

bool MoveGenerator::isKingAttacked(const Board& board, Color color) const{
	uint64_t kingSquare = board.getBitboard(color, KING);
	int kingBoardNumber = std::countr_zero(kingSquare);
	Color attackerColor = (color == WHITE) ? BLACK : WHITE;

	return isSquareAttacked(board, kingBoardNumber, attackerColor);
}


uint64_t MoveGenerator::getKnightMoves(const Board& board, Color color, uint64_t piecePosition) const {
	return calculateKnightMoves(board, color, piecePosition);
}

uint64_t MoveGenerator::getPawnMoves(const Board& board, Color color, uint64_t piecePosition) const {
	return singlePushPawn(board, color, piecePosition) | diagonalStepPawn(board, color, piecePosition);
}

uint64_t MoveGenerator::getBishopMoves(const Board& board, Color color, uint64_t piecePosition) const {
	return allRayMoves(board, color, PieceType::BISHOP, diagonalDirectionsVector, 4, piecePosition);
}

uint64_t MoveGenerator::getRookMoves(const Board& board, Color color, uint64_t piecePosition) const {
	return allRayMoves(board, color, PieceType::ROOK, straightDirectionsVector, 4, piecePosition);
}

uint64_t MoveGenerator::getQueenMoves(const Board& board, Color color, uint64_t piecePosition) const {
	return allRayMoves(board, color, PieceType::QUEEN, allDirectionsVector, 8, piecePosition);
}

uint64_t MoveGenerator::getKingMoves(const Board& board, Color color, uint64_t piecePosition) const {
	return diagonalStep(board, color, piecePosition) | straightStep(board, color, piecePosition);
}

