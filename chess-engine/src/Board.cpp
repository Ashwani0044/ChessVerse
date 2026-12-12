#include "chess/Board.hpp"
#include <iostream>
#include <stdexcept>
using namespace std;

namespace Chess {
    Board::Board() {
        initializeBoard();
    }

    // initializing all pieces
    void Board::initializeBoard() {

        for(int i=0; i<8; i++) {
            for(int j=0; j<8; j++) {
                squares[i][j] = Piece(); // place all squares as empty
            }
        }

        // arrangement of pieces
        PieceType backRow[8] = {
            PieceType::Rook,
            PieceType::Knight,
            PieceType::Bishop,
            PieceType::Queen,
            PieceType::King,
            PieceType::Bishop,
            PieceType::Knight,
            PieceType::Rook
        };

        // placing black pieces
        for(int col=0; col<8; col++) {

            squares[0][col] = Piece(backRow[col], Color::Black);

            squares[1][col] = Piece(PieceType::Pawn, Color::Black);
        }

        // placing white pieces
        for(int col=0; col<8; col++) {

            squares[6][col] = Piece(backRow[col], Color::White);

            squares[7][col] = Piece(PieceType::Pawn, Color::White);
        }
    }

    // get a piece
    Piece Board::getPiece(int r, int c) const {

        if(r < 0 || r >= 8 || c < 0 || c >= 8) {
            throw out_of_range("Invalid Board Position");
        }

        return squares[r][c];
    }

    // set a piece
    void Board::setPiece(int row, int col, Piece piece) {

        if (row < 0 || row >= 8 || col < 0 || col >= 8) {
            throw std::out_of_range("Invalid board position");
        }
        
        squares[row][col] = piece;
        
    }

    // display the board
    void Board::displayBoard() const {

        std::cout << "\n";
        
        for (int row = 0; row < 8; row++) {
        
            std::cout << 8 - row << "  ";
        
            for (int col = 0; col < 8; col++) {
        
                Piece piece = squares[row][col];
        
                char symbol = '.';
        
                switch (piece.type) {
        
                    case PieceType::Pawn:   symbol = 'P'; break;
                    case PieceType::Knight: symbol = 'N'; break;
                    case PieceType::Bishop: symbol = 'B'; break;
                    case PieceType::Rook:   symbol = 'R'; break;
                    case PieceType::Queen:  symbol = 'Q'; break;
                    case PieceType::King:   symbol = 'K'; break;
                    default: break;
        
                }
        
                // Lowercase represents black pieces
                if (piece.color == Color::Black && !piece.isEmpty()) {
                    symbol = static_cast<char>(symbol - 'A' + 'a');
                }
        
                std::cout << symbol << "  ";
        
            }
        
            std::cout << "\n";
        
        }
        
        std::cout << "\n   a  b  c  d  e  f  g  h\n";
        
    }
}