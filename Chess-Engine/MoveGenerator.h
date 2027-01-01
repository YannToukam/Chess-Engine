#pragma once
#include <cstdint>
#include "types.h"
#include "Board.h"
#include "Move.h"
#include <vector>
#include <bit>

class MoveGenerator {

private:
	uint64_t rayGenerator(const Direction direction, const uint64_t pieceBit, const uint64_t friendOccupied, const uint64_t enemyOccupied) const;
	uint64_t allRayMoves(const Board& board, const Color color, const PieceType pieceType, const Direction* directionVector, const size_t numDirections, uint64_t piecePosition) const;
	uint64_t rayDirection(Direction direction, uint64_t previousStep) const;
	uint64_t calculateKnightMoves(const Board& board, Color color, uint64_t piecePosition) const;
	void addMoves(int origin, uint64_t destinations, std::vector<Move>& moves, PieceType pieceType) const;
	void addRookMoves(const Board& board, Color color, std::vector<Move>& moves) const;
	void addBishopMoves(const Board& board, Color color, std::vector<Move>& moves) const;
	void addQueenMoves(const Board& board, Color color, std::vector<Move>& moves) const;
	void addKingMoves(const Board& board, Color color, std::vector<Move>& moves) const;
	void addPawnMoves(const Board& board, Color color, std::vector<Move>& moves) const;
	void addKnightMoves(const Board& board, Color color, std::vector<Move>& moves) const;



public:
	MoveGenerator() = default;
	std::vector<Move> getPossibleMoves(const Board& bitboards, Color color) const;
	uint64_t getKingMoves(const Board& board, Color color, uint64_t piecePosition) const;
	uint64_t getQueenMoves(const Board& board, Color color, uint64_t piecePosition) const;
	uint64_t getKnightMoves(const Board& board, Color color, uint64_t piecePosition) const;
	uint64_t getBishopMoves(const Board& board, Color color, uint64_t piecePosition) const;
	uint64_t getRookMoves(const Board& board, Color color, uint64_t piecePosition) const;
	uint64_t getPawnMoves(const Board& board, Color color, uint64_t piecePosition) const;
	uint64_t singlePushPawn(const Board& board, Color color, uint64_t piecePosition) const;
	uint64_t diagonalStepPawn(const Board& board, Color color, uint64_t piecePosition) const;
	uint64_t diagonalStep(const Board& board, Color color, uint64_t piecePosition) const;
	uint64_t straightStep(const Board& board, Color color, uint64_t piecePosition) const;
	bool isSquareAttacked(const Board& board, int square, Color attackerColor) const;
	bool isKingAttacked(const Board& board, Color color) const;
	std::vector<Move> getLegalMoves(const Board& board, Color color) const;
	uint64_t perft(const Board& board, int depth) const;


};