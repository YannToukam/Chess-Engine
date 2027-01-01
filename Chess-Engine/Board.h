#pragma once
#include <cstdint>
#include "types.h"
#include "Move.h"

class Board {

private:
	uint64_t bitboards[2][6] = {};
	Color sideToMove = WHITE;
public:
	Board() = default;
	uint64_t getBitboard(Color color, PieceType pieceType) const;
	void setBitboard(Color color, PieceType pieceType, uint64_t bitboard);
	void printBitboard() const;
	void printBitboard(uint64_t bitboard) const;
	void setStartingPositions();
	void makeMove(Move move);
	uint64_t getEmptyCells() const;
	uint64_t getEmptyCells(Color color) const;
	uint64_t getOccupied() const;
	uint64_t sameColorOccupied(Color color) const;
	uint64_t differentColorOccupied(Color color) const;
	Color getSideToMove() const;

};