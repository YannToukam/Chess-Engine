#pragma once
#include <cstdint>
#include "types.h"

class Board {

private:
	uint64_t bitboards[2][6];
public:
	Board() = default;
	uint64_t getBitboard(Color color, PieceType pieceType) const {};
	void setBitboard(Color color, PieceType pieceType, uint64_t bitboard) {};
	uint64_t singlePushPawn(Color color, PieceType pieceType) {};
	uint64_t getEmptyCells() const {};
	uint64_t getOccupied() const {};
	uint64_t sameColorOccupied(Color color) const {};
	uint64_t differentColorOccupied(Color color) const {};

};