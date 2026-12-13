#ifndef CHESS_MOVE_HPP
#define CHESS_MOVE_HPP

namespace Chess {

    struct Square {
        int row;
        int col;

        Square(int r, int c) : row(r), col(c) {}
        
        bool isValid() const {
            return row >= 0 && row < 8 && col >= 0 && col < 8;
        }
    };


    struct Move {

        Square from;
        Square to;

        PieceType promotion;


        Move(Square start, Square destination) : from(start), to(destination), promotion(PieceType::None) {}

        Move(Square start, Square destination, PieceType promotedPiece)
        : from(start),
          to(destination),
          promotion(promotedPiece) {}
        
    };

}

# endif