#pragma once

enum Color { WHITE, BLACK };
enum PieceType { PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING };
enum Direction { NORTH, SOUTH, EAST, WEST, NORTHEAST, NORTHWEST, SOUTHEAST, SOUTHWEST };

const char letters[2][7] = { "PNBRQK", "pnbrqk" };
static constexpr uint64_t notHFile = 0x7f7f7f7f7f7f7f7f;
static constexpr uint64_t notAFile = 0xfefefefefefefefe;
static constexpr uint64_t notGHFile = 0x3f3f3f3f3f3f3f3f;
static constexpr uint64_t notABFile = 0xfcfcfcfcfcfcfcfc;
static constexpr uint64_t gRow = 0x00ff000000000000;
static constexpr uint64_t bRow = 0xff00;
static constexpr uint64_t fRow = 0x0000ff0000000000;
static constexpr uint64_t cRow = 0xff0000;
constexpr Direction allDirectionsVector[8] = { NORTH, SOUTH, EAST, WEST, NORTHEAST, NORTHWEST, SOUTHEAST, SOUTHWEST };
constexpr Direction diagonalDirectionsVector[4] = { NORTHEAST, NORTHWEST, SOUTHEAST, SOUTHWEST };
constexpr Direction straightDirectionsVector[4] = { NORTH, SOUTH, EAST, WEST };
constexpr PieceType allPieceTypes[6] = { PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING };
constexpr int piecePoints[6] = { 100, 320, 330, 500, 900, 0 };
