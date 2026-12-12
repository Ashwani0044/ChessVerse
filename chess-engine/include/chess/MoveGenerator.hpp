#ifndef CHESS_MOVE_GENERATOR_HPP
#define CHESS_MOVE_GENERATOR_HPP

#include "Board.hpp"
#include "Move.hpp"
#include <vector>

namespace Chess {

class MoveGenerator {
public:

    // Generate all possible pawn moves from a given square.
    static std::vector<Move> generatePawnMoves(
        const Board& board,
        Square position
    );

    static std::vector<Move> generateKnightMoves(
        const Board& board,
        Square position
    );

    static std::vector<Move> generateBishopMoves(
        const Board& board,
        Square position
    );

    static std::vector<Move> generateRookMoves(
        const Board& board,
        Square position
    );

    static std::vector<Move> generateQueenMoves(
        const Board& board,
        Square position
    );

    static std::vector<Move> generateKingMoves(
        const Board& board,
        Square position
    );
};

}

#endif