#pragma once
#include "MoveGenerator.h"
#include "Evaluator.h"
#include <vector>


class Search {

private :
	MoveGenerator moveGen;
	Evaluator evaluator;

public :
	int search(const Board& board, int depth) const;


};