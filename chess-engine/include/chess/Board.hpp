# ifndef CHESS_BOARD_HPP
# define CHESS_BOARD_HPP


# include "Piece.hpp"
# include <array>
using namespace std;

namespace Chess {

    class Board {
        private:

        array<array<Piece, 8>, 8> squares; // 8 X 8 chess board

        public:
        Board();

        void initializeBoard(); // initialize the standard chess position

        // get piece at a particular position
        Piece getPiece(int row, int col) const;     

        // place a piece at a particular position
        void setPiece(int row, int col, Piece piece);

        // display the board
        void displayBoard() const;
    };
}


# endif