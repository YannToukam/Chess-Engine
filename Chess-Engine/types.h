#pragma once

enum Color { WHITE, BLACK };
enum PieceType { PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING };
enum Direction { NORTH, SOUTH, EAST, WEST, NORTHEAST, NORTHWEST, SOUTHEAST, SOUTHWEST };

const char letters[2][7] = { "PNBRQK", "pnbrqk" };
constexpr Direction allDirectionsVector[8] = { NORTH, SOUTH, EAST, WEST, NORTHEAST, NORTHWEST, SOUTHEAST, SOUTHWEST };
constexpr Direction diagonalDirectionsVector[4] = { NORTHEAST, NORTHWEST, SOUTHEAST, SOUTHWEST };
constexpr Direction straightDirectionsVector[4] = { NORTH, SOUTH, EAST, WEST };
