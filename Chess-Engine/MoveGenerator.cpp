#include <cstdint>
#include "Board.h"
#include "types.h"
#include "MoveGenerator.h"
#include <vector>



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

uint64_t MoveGenerator::allRayMoves(const Board& board, const Color color, const PieceType pieceType, const Direction* directionVector, const size_t numDirections) const {
	uint64_t piecePosition = board.getBitboard(color, pieceType);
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

void MoveGenerator::addMoves(int origin, uint64_t destinations, std::vector<Move>& moves) const {
	Move newMove = Move(origin, destinations);
	moves.push_back(newMove);
}

uint64_t MoveGenerator::diagonalStep(const Board& board, Color color, PieceType pieceType) const {
		

	uint64_t diagTopRight = (board.getBitboard(color, pieceType) & notHFile) << 9;
	uint64_t diagTopLeft = (board.getBitboard(color, pieceType) & notAFile) << 7;

	uint64_t diagBottomRight = (board.getBitboard(color, pieceType) & notHFile) >> 7;
	uint64_t diagBottomLeft = (board.getBitboard(color, pieceType) & notAFile) >> 9;

	uint64_t sameColorPieces = board.sameColorOccupied(color);


	return (diagTopLeft & ~sameColorPieces) | (diagTopRight & ~sameColorPieces) | (diagBottomLeft & ~sameColorPieces) | (diagBottomRight & ~sameColorPieces);
}

uint64_t MoveGenerator::straightStep(const Board& board, Color color, PieceType pieceType) const {
	uint64_t forward	= board.getBitboard(color, pieceType) << 8;
	uint64_t backward	= board.getBitboard(color, pieceType) >> 8;

	uint64_t right		= (board.getBitboard(color, pieceType) & notHFile) << 1;
	uint64_t left		= (board.getBitboard(color, pieceType) & notAFile) >> 1;

	uint64_t sameColorPieces = board.sameColorOccupied(color);

	return (forward & ~sameColorPieces) | (backward & ~sameColorPieces) | (right & ~sameColorPieces) | (left & ~sameColorPieces);
}

uint64_t MoveGenerator::singlePushPawn(const Board& board, Color color) const {
	uint64_t pawnPosition = board.getBitboard(color, PieceType::PAWN);
	uint64_t singleStep = (color == Color::WHITE) ? (pawnPosition << 8) : (pawnPosition >> 8);

	uint64_t emptyCells = board.getEmptyCells();
	return (singleStep & emptyCells);
}

uint64_t MoveGenerator::getBishopMoves(const Board& board, Color color) const {
	return allRayMoves(board, color, PieceType::BISHOP, diagonalDirectionsVector, 4);
}

uint64_t MoveGenerator::getRookMoves(const Board& board, Color color) const {
	return allRayMoves(board, color, PieceType::ROOK, straightDirectionsVector, 4);
}

uint64_t MoveGenerator::getQueenMoves(const Board& board, Color color) const {
	return allRayMoves(board, color, PieceType::QUEEN, allDirectionsVector, 8);
}

uint64_t MoveGenerator::getKingMoves(const Board& board, Color color) const {
	return diagonalStep(board, color, PieceType::KING) | straightStep(board, color, PieceType::KING);
}

