#include <iostream>
#include <cstdint>
#include "types.h"

class Board {

private:
	uint64_t bitboards[2][6];

public:
	Board() = default;

	uint64_t getBitboard(Color color, PieceType pieceType) const {
		return bitboards[color][pieceType];
	}

	void setBitboard(Color color, PieceType pieceType, uint64_t bitboard) {
		bitboards[color][pieceType] = bitboard;
	}

	uint64_t getEmptyCells() const {
		return ~(bitboards[Color::WHITE][PAWN] | bitboards[Color::WHITE][KNIGHT] | bitboards[Color::WHITE][BISHOP] | bitboards[Color::WHITE][ROOK] | bitboards[Color::WHITE][QUEEN] | bitboards[Color::WHITE][KING] |
			bitboards[Color::BLACK][PAWN] | bitboards[Color::BLACK][KNIGHT] | bitboards[Color::BLACK][BISHOP] | bitboards[Color::BLACK][ROOK] | bitboards[Color::BLACK][QUEEN] | bitboards[Color::BLACK][KING]);
	};

	uint64_t getEmptyCells(Color color) const {
		return ~(bitboards[color][PAWN] | bitboards[color][KNIGHT] | bitboards[color][BISHOP] | bitboards[color][ROOK] | bitboards[color][QUEEN] | bitboards[color][KING]);
	};

	uint64_t getOccupied() const {
		return (bitboards[Color::WHITE][PAWN] | bitboards[Color::WHITE][KNIGHT] | bitboards[Color::WHITE][BISHOP] | bitboards[Color::WHITE][ROOK] | bitboards[Color::WHITE][QUEEN] | bitboards[Color::WHITE][KING])
				| bitboards[Color::BLACK][PAWN] | bitboards[Color::BLACK][KNIGHT] | bitboards[Color::BLACK][BISHOP] | bitboards[Color::BLACK][ROOK] | bitboards[Color::BLACK][QUEEN] | bitboards[Color::BLACK][KING];
	};

	uint64_t sameColorOccupied(Color color) const {
		return (bitboards[color][PAWN] | bitboards[color][KNIGHT] | bitboards[color][BISHOP] | bitboards[color][ROOK] | bitboards[color][QUEEN] | bitboards[color][KING]);
	};

	uint64_t differentColorOccupied(Color color) const {
		Color reversedColor = (color == WHITE) ? BLACK : WHITE;
		return (bitboards[reversedColor][PAWN] | bitboards[reversedColor][KNIGHT] | bitboards[reversedColor][BISHOP] | bitboards[reversedColor][ROOK] | bitboards[reversedColor][QUEEN] | bitboards[reversedColor][KING]);
	};

	





};