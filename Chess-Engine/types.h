#pragma once

constexpr enum Color { WHITE, BLACK };
constexpr enum PieceType { PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING };
constexpr enum Direction { NORTH, SOUTH, EAST, WEST, NORTHEAST, NORTHWEST, SOUTHEAST, SOUTHWEST };

constexpr Direction allDirectionsVector[8] = { NORTH, SOUTH, EAST, WEST, NORTHEAST, NORTHWEST, SOUTHEAST, SOUTHWEST };
constexpr Direction diagonalDirectionsVector[4] = { NORTHEAST, NORTHWEST, SOUTHEAST, SOUTHWEST };
constexpr Direction straightDirectionsVector[4] = { NORTH, SOUTH, EAST, WEST };
