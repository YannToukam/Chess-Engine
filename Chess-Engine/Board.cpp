#include <iostream>
#include "Board.h"
#include "Move.h"

uint64_t Board::getBitboard(Color color, PieceType pieceType) const {
	return bitboards[color][pieceType];
}

Color Board::getSideToMove() const{
	return sideToMove;
}

void Board::setBitboard(Color color, PieceType pieceType, uint64_t bitboard) {
	bitboards[color][pieceType] = bitboard;
}

void Board::makeMove(Move move) {
	uint64_t fromBit = 1ULL << move.origin;
	uint64_t destinationBit = 1ULL << move.destination;

	uint64_t pieceBitboard = getBitboard(sideToMove, move.pieceType);
	uint64_t destinationBitboard = getBitboard(sideToMove, move.pieceType);

	//Clear the piece from its original square
	pieceBitboard = pieceBitboard & ~fromBit;
	Color enemyColor = (sideToMove == Color::WHITE) ? Color::BLACK : Color::WHITE;
	
	//remove captured pieces
	for (int pieceIndex = 0; pieceIndex < 6; pieceIndex++) {
		bitboards[enemyColor][pieceIndex] = bitboards[enemyColor][pieceIndex] & ~destinationBit;
	}
				
	//place the piece at its destination square
	pieceBitboard = pieceBitboard | destinationBit;

	setBitboard(sideToMove, move.pieceType, pieceBitboard);

	this->sideToMove = (this->sideToMove == Color::WHITE) ? Color::BLACK : Color::WHITE;
	
}


void Board::printBitboard() const {
	for (int rank = 7; rank >= 0; --rank) {
		for (int file = 0; file < 8; ++file) {
			uint64_t mask = 1ULL << (rank * 8 + file);
			char symbol = '.';
			bool found = false;

			for (int colorIndex = 0; colorIndex < 2 && !found; colorIndex++) {
				for (int pieceIndex = 0; pieceIndex < 6; pieceIndex++) {
					if (bitboards[colorIndex][pieceIndex] & mask) {
						symbol = letters[colorIndex][pieceIndex];
						found = true;
						break;
					}
				}
			}

			std::cout << symbol << " ";
		}
		std::cout << std::endl;
	}
	std::cout << std::endl;
}

void Board::printBitboard(uint64_t bitboard) const {
	for (int rank = 7; rank >= 0; --rank) {
		for (int file = 0; file < 8; ++file) {
			uint64_t mask = 1ULL << (rank * 8 + file);
			std::cout << ((bitboard & mask) ? '1' : '0') << " ";
		}
		std::cout << std::endl;
	}
	std::cout << std::endl;
}

void Board::setStartingPositions() {

	bitboards[Color::WHITE][ROOK] = 0x81ULL;
	bitboards[Color::BLACK][ROOK] = bitboards[Color::WHITE][ROOK] << 56;

	bitboards[Color::WHITE][KNIGHT] = 0x42ULL;
	bitboards[Color::BLACK][KNIGHT] = bitboards[Color::WHITE][KNIGHT] << 56;

	bitboards[Color::WHITE][BISHOP] = 0x24ULL;
	bitboards[Color::BLACK][BISHOP] = bitboards[Color::WHITE][BISHOP] << 56;

	bitboards[Color::WHITE][QUEEN] = 0x8ULL;
	bitboards[Color::BLACK][QUEEN] = bitboards[Color::WHITE][QUEEN] << 56;

	bitboards[Color::WHITE][KING] = 0x10ULL;
	bitboards[Color::BLACK][KING] = bitboards[Color::WHITE][KING] << 56;

	bitboards[Color::WHITE][PAWN] = 0xFF00ULL;
	bitboards[Color::BLACK][PAWN] = bitboards[Color::WHITE][PAWN] << 40;

}

uint64_t Board::getEmptyCells() const {
	return ~(bitboards[Color::WHITE][PAWN] | bitboards[Color::WHITE][KNIGHT] | bitboards[Color::WHITE][BISHOP] | bitboards[Color::WHITE][ROOK] | bitboards[Color::WHITE][QUEEN] | bitboards[Color::WHITE][KING] |
		bitboards[Color::BLACK][PAWN] | bitboards[Color::BLACK][KNIGHT] | bitboards[Color::BLACK][BISHOP] | bitboards[Color::BLACK][ROOK] | bitboards[Color::BLACK][QUEEN] | bitboards[Color::BLACK][KING]);
};

uint64_t Board::getEmptyCells(Color color) const {
	return ~(bitboards[color][PAWN] | bitboards[color][KNIGHT] | bitboards[color][BISHOP] | bitboards[color][ROOK] | bitboards[color][QUEEN] | bitboards[color][KING]);
};

uint64_t Board::getOccupied() const {
	return (bitboards[Color::WHITE][PAWN] | bitboards[Color::WHITE][KNIGHT] | bitboards[Color::WHITE][BISHOP] | bitboards[Color::WHITE][ROOK] | bitboards[Color::WHITE][QUEEN] | bitboards[Color::WHITE][KING])
			| bitboards[Color::BLACK][PAWN] | bitboards[Color::BLACK][KNIGHT] | bitboards[Color::BLACK][BISHOP] | bitboards[Color::BLACK][ROOK] | bitboards[Color::BLACK][QUEEN] | bitboards[Color::BLACK][KING];
};

uint64_t Board::sameColorOccupied(Color color) const {
	return (bitboards[color][PAWN] | bitboards[color][KNIGHT] | bitboards[color][BISHOP] | bitboards[color][ROOK] | bitboards[color][QUEEN] | bitboards[color][KING]);
};

uint64_t Board::differentColorOccupied(Color color) const {
	Color reversedColor = (color == WHITE) ? BLACK : WHITE;
	return (bitboards[reversedColor][PAWN] | bitboards[reversedColor][KNIGHT] | bitboards[reversedColor][BISHOP] | bitboards[reversedColor][ROOK] | bitboards[reversedColor][QUEEN] | bitboards[reversedColor][KING]);
};

	