#pragma once
#include <cstdint>
#include "types.h"
#include "Board.h"
#include "Move.h"
#include <vector>

class MoveGenerator {

private:
	static constexpr uint64_t notHFile = 0x7f7f7f7f7f7f7f7f;
	static constexpr uint64_t notAFile = 0xfefefefefefefefe;
	uint64_t rayGenerator(const Direction direction, const uint64_t pieceBit, const uint64_t friendOccupied, const uint64_t enemyOccupied) const;
	uint64_t allRayMoves(const Board& board, const Color color, const PieceType pieceType, const Direction* directionVector, const size_t numDirections, uint64_t piecePosition) const;
	uint64_t rayDirection(Direction direction, uint64_t previousStep) const;
	void addMoves(int origin, uint64_t destinations, std::vector<Move>& moves) const;
	void addRookMoves(const Board& board, Color color, std::vector<Move>& moves) const;
	void addBishopMoves(const Board& board, Color color, std::vector<Move>& moves) const;
	void addQueenMoves(const Board& board, Color color, std::vector<Move>& moves) const;
	void addKingMoves(const Board& board, Color color, std::vector<Move>& moves) const;
	void addPawnMoves(const Board& board, Color color, std::vector<Move>& moves) const;



public:
	MoveGenerator() = default;
	std::vector<Move> getPossibleMoves(const Board& bitboards, Color color) const;
	uint64_t getKingMoves(const Board& board, Color color) const;
	uint64_t getQueenMoves(const Board& board, Color color, uint64_t piecePosition) const;
	uint64_t getBishopMoves(const Board& board, Color color, uint64_t piecePosition) const;
	uint64_t getRookMoves(const Board& board, Color color, uint64_t piecePosition) const;
	uint64_t singlePushPawn(const Board& board, Color color) const;
	uint64_t diagonalStep(const Board& board, Color color, PieceType pieceType) const;
	uint64_t straightStep(const Board& board, Color color, PieceType pieceType) const;


};